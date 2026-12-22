import unittest

from ac_search import ak, miller_schupp, search, words_w
from ac_verify import verify


class TestSearch(unittest.TestCase):
    def test_solution_is_verified(self):
        start = miller_schupp(1, (2,))
        moves, _ = search(start)
        self.assertIsNotNone(moves)
        self.assertTrue(verify(start, moves, 2))

    def test_w_has_zero_x_exponent(self):
        for w in words_w(4):
            self.assertEqual(w.count(1), w.count(-1))

    def test_ak_shape(self):
        self.assertEqual([len(r) for r in ak(3)], [7, 6])


if __name__ == "__main__":
    unittest.main()
