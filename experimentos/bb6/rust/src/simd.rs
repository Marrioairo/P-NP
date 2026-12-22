//! Lo mismo que `Tramo::bloque::<3, T>`, con 8 tramos a la vez (AVX-512).
//! Cuando un carril no cumple el margen, lo avanza el codigo escalar.

use super::*;
use std::arch::x86_64::*;

pub fn disponible() -> bool {
    is_x86_feature_detected!("avx512f") && is_x86_feature_detected!("avx512dq")
        && is_x86_feature_detected!("avx512ifma")
}

/// Tablas en columnas, para `gather`.
pub struct Columnas {
    c: Vec<i64>,
    s: Vec<i64>,
    sig: Vec<i64>,
    f: [Vec<i64>; 6],
}

impl Columnas {
    pub fn nueva(t: &[Salto], f: &[Forma]) -> Self {
        // asu nunca es positivo; se guarda su valor absoluto.
        assert!(f.iter().all(|x| x.aa >= 0 && x.ss >= 0 && x.asu <= 0));
        Columnas {
            c: t.iter().map(|x| x.c as i64).collect(),
            s: t.iter().map(|x| x.s as i64).collect(),
            sig: t.iter().map(|x| x.sig as i64).collect(),
            f: [
                f.iter().map(|x| x.aa).collect(),
                f.iter().map(|x| -x.asu).collect(),
                f.iter().map(|x| x.ss).collect(),
                f.iter().map(|x| x.a).collect(),
                f.iter().map(|x| x.s).collect(),
                f.iter().map(|x| x.u).collect(),
            ],
        }
    }
}

const N: usize = 8;

/// Avanza los 8 tramos hasta que alguno termina; devuelve cual.
#[target_feature(enable = "avx512f,avx512dq,avx512ifma")]
pub unsafe fn correr<const T: bool>(z: &mut [Tramo], t: &[Salto], f: &[Forma], col: &Columnas) -> usize {
    assert_eq!(z.len(), N);
    // Tramos chicos (S < 2^42): solo escalar hasta que crezcan.
    for (j, x) in z.iter_mut().enumerate() {
        while x.a + x.b < 1 << 42 {
            if !x.avanzar::<T>(t, f) {
                return j;
            }
        }
    }
    let k = 3 * K as i64;
    let uno = _mm512_set1_epi64(1);
    let m = _mm512_set1_epi64(16i64 << k);
    let dos_k = _mm512_set1_pd((1u64 << k) as f64);
    let vk = _mm512_set1_epi64(k);
    let m12 = _mm512_set1_epi64((1 << K) - 1);
    let m52 = _mm512_set1_epi64((1 << 52) - 1);
    let cero = _mm512_setzero_si512();
    macro_rules! junta { ($e:expr) => {{ let mut v = [0i64; N]; for j in 0..N { v[j] = $e(&z[j]); } _mm512_loadu_si512(v.as_ptr() as *const _) }}; }
    macro_rules! g { ($i:expr, $v:expr) => { _mm512_i64gather_epi64::<8>($i, $v.as_ptr() as *const _) }; }
    let mut a = junta!(|x: &Tramo| x.a);
    let mut s = junta!(|x: &Tramo| x.a + x.b);
    let mut i = junta!(|x: &Tramo| x.i as i64);
    let fin = junta!(|x: &Tramo| x.fin as i64);
    let (mut t0, mut t1, mut t2) = (cero, cero, cero);
    loop {
        let q = _mm512_cvttpd_epi64(_mm512_div_pd(_mm512_mul_pd(_mm512_cvtepi64_pd(a), dos_k), _mm512_cvtepi64_pd(s)));
        let r = _mm512_sub_epi64(_mm512_slli_epi64::<36>(a), _mm512_mullo_epi64(q, s));
        let i2 = _mm512_add_epi64(i, vk);
        let ok = _mm512_cmpge_epi64_mask(r, m) & _mm512_cmple_epi64_mask(r, _mm512_sub_epi64(s, m))
            & _mm512_cmple_epi64_mask(i2, fin);
        // paridades: (a & 1) | (b & 1) << 1, con b = s - a
        let pb = _mm512_and_si512(_mm512_sub_epi64(s, a), uno);
        let mut par = _mm512_slli_epi64::<12>(_mm512_or_si512(_mm512_and_si512(a, uno), _mm512_slli_epi64::<1>(pb)));
        let (mut x, mut y) = (a, s);
        let (mut lo, mut hi) = (cero, cero);
        for j in 0..3 {
            let bits = _mm512_and_si512(match j {
                0 => _mm512_srli_epi64::<24>(q),
                1 => _mm512_srli_epi64::<12>(q),
                _ => q,
            }, m12);
            let e = _mm512_or_si512(par, bits); // bits < 4096 y par < 16384: siempre dentro
            if T {
                // Aritmetica modulo 2^104 en dos partes de 52 bits. La suma
                // real de 36 visitas es < 36 * 2 * (S/2)^2 < 2^104 si S < 2^49.
                let cu = |u, v| (_mm512_madd52lo_epu64(cero, u, v), _mm512_madd52hi_epu64(cero, u, v));
                let (xx, xy, yy) = (cu(x, x), cu(x, y), cu(y, y));
                for (n, p) in [(0, xx), (2, yy)] {
                    let w = g!(e, col.f[n]);
                    lo = _mm512_madd52lo_epu64(lo, p.0, w);
                    hi = _mm512_madd52hi_epu64(hi, p.0, w);
                    hi = _mm512_madd52lo_epu64(hi, p.1, w);
                }
                let w = g!(e, col.f[1]);
                lo = _mm512_sub_epi64(lo, _mm512_madd52lo_epu64(cero, xy.0, w));
                hi = _mm512_sub_epi64(hi, _mm512_madd52hi_epu64(_mm512_madd52lo_epu64(cero, xy.1, w), xy.0, w));
                for (n, p) in [(3, x), (4, y)] {
                    // coeficiente con signo: w = (w mod 2^52) - 2^52 [w < 0]
                    let w = g!(e, col.f[n]);
                    lo = _mm512_madd52lo_epu64(lo, p, w);
                    hi = _mm512_madd52hi_epu64(hi, p, w);
                    hi = _mm512_mask_sub_epi64(hi, _mm512_movepi64_mask(w), hi, p);
                }
                lo = _mm512_add_epi64(lo, g!(e, col.f[5]));
            }
            x = _mm512_add_epi64(
                _mm512_sub_epi64(_mm512_slli_epi64::<12>(x), _mm512_mullo_epi64(bits, y)), g!(e, col.c));
            y = _mm512_add_epi64(y, g!(e, col.s));
            par = g!(e, col.sig);
        }
        a = _mm512_mask_mov_epi64(a, ok, x);
        s = _mm512_mask_mov_epi64(s, ok, y);
        i = _mm512_mask_mov_epi64(i, ok, i2);
        if T {
            hi = _mm512_and_si512(_mm512_add_epi64(hi, _mm512_srai_epi64::<52>(lo)), m52);
            lo = _mm512_and_si512(lo, m52);
            t0 = _mm512_mask_add_epi64(t0, ok, t0, lo);
            t1 = _mm512_mask_add_epi64(t1, ok, t1, hi);
            t1 = _mm512_add_epi64(t1, _mm512_srli_epi64::<52>(t0));
            t0 = _mm512_and_si512(t0, m52);
            t2 = _mm512_add_epi64(t2, _mm512_srli_epi64::<52>(t1));
            t1 = _mm512_and_si512(t1, m52);
        }
        if ok != 0xff {
            let (mut va, mut vs, mut vi) = ([0i64; N], [0i64; N], [0i64; N]);
            _mm512_storeu_si512(va.as_mut_ptr() as *mut _, a);
            _mm512_storeu_si512(vs.as_mut_ptr() as *mut _, s);
            _mm512_storeu_si512(vi.as_mut_ptr() as *mut _, i);
            let mut fuera = None;
            for j in 0..N {
                if ok >> j & 1 == 0 {
                    let w = &mut z[j];
                    (w.a, w.b, w.i) = (va[j], vs[j] - va[j], vi[j] as u64);
                    if !w.avanzar::<T>(t, f) && fuera.is_none() {
                        fuera = Some(j);
                    }
                    (va[j], vs[j], vi[j]) = (w.a, w.a + w.b, w.i as i64);
                }
            }
            if let Some(j) = fuera {
                let (mut u0, mut u1, mut u2) = ([0u64; N], [0u64; N], [0u64; N]);
                _mm512_storeu_si512(u0.as_mut_ptr() as *mut _, t0);
                _mm512_storeu_si512(u1.as_mut_ptr() as *mut _, t1);
                _mm512_storeu_si512(u2.as_mut_ptr() as *mut _, t2);
                for n in 0..N {
                    let w = &mut z[n];
                    (w.a, w.b, w.i) = (va[n], vs[n] - va[n], vi[n] as u64);
                    // t0 + t1 2^52 + t2 2^104
                    w.sumar(u0[n] as u128 | (u1[n] as u128) << 52);
                    w.sumar((u2[n] as u128) << 104);
                    w.hi += (u2[n] as u128) >> 24;
                }
                return j;
            }
            a = _mm512_loadu_si512(va.as_ptr() as *const _);
            s = _mm512_loadu_si512(vs.as_ptr() as *const _);
            i = _mm512_loadu_si512(vi.as_ptr() as *const _);
        }
    }
}
