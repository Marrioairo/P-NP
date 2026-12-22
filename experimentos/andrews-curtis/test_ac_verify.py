import random
import unittest

from ac_verify import apply_move, is_trivial, reduce_word, verify


def invert_move(m):
    if m[0] == "mul":
        return ("mul", m[1], m[2], -m[3])
    if m[0] == "inv":
        return m
    return ("conj", m[1], -m[2])


class TestAC(unittest.TestCase):
    def test_trivial_start(self):
        self.assertTrue(verify([(1,), (2,)], [], 2))

    def test_hand_example(self):
        # <x,y | x y, y> -> r0 <- r0 * r1^-1 = x  => trivial
        self.assertTrue(verify([(1, 2), (2,)], [("mul", 0, 1, -1)], 2))

    def test_bad_sequence_fails(self):
        self.assertFalse(verify([(1, 2), (2,)], [("inv", 0)], 2))

    def test_scramble_and_reverse(self):
        rng = random.Random(0)
        for _ in range(200):
            n = 2
            rels = ((1,), (2,))
            moves = []
            for _ in range(rng.randint(1, 12)):
                k = rng.choice(["mul", "inv", "conj"])
                i = rng.randrange(n)
                if k == "mul":
                    m = ("mul", i, 1 - i, rng.choice([1, -1]))
                elif k == "inv":
                    m = ("inv", i)
                else:
                    m = ("conj", i, rng.choice([1, 2, -1, -2]))
                rels = apply_move(rels, m)
                moves.append(m)
            back = [invert_move(m) for m in reversed(moves)]
            self.assertTrue(verify(rels, back, n))

    def test_reduce(self):
        self.assertEqual(reduce_word((1, 2, -2, -1, 3)), (3,))

    def test_not_trivial_group(self):
        self.assertFalse(is_trivial(((1, 1), (2,)), 2))


if __name__ == "__main__":
    unittest.main()
