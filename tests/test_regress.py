"""Check data accounting with objdiff-style units and no game files."""

import unittest
from unittest.mock import patch

from tools.regress import data_counts, data_regressed


def unit(size, matched, linked):
    counts = {"total_data": size, "matched_data": matched, "complete_data": linked}
    return {"measures": {key: str(value) for key, value in counts.items() if value}}


class DataCoverage(unittest.TestCase):
    def setUp(self):
        self.full = {"main": unit(100, 100, 100)}
        output = patch("tools.regress.print", create=True)
        output.start()
        self.addCleanup(output.stop)

    def test_extracted_object_and_omitted_zeroes(self):
        extracted = {"main": unit(92, 92, 92), "auto": unit(8, 0, 0)}
        self.assertEqual(data_counts(extracted), (92, 92, 100))
        self.assertFalse(data_regressed(extracted, self.full))
        self.assertTrue(data_regressed(self.full, extracted))

    def test_one_byte_loss_in_either_measure(self):
        self.assertTrue(data_regressed(self.full, {"main": unit(100, 99, 100)}))
        self.assertTrue(data_regressed(self.full, {"main": unit(100, 100, 99)}))

    def test_new_split_preserves_coverage(self):
        self.assertFalse(data_regressed(self.full, {"a": unit(60, 60, 60), "b": unit(40, 40, 40)}))

    def test_missing_or_unmatched_range(self):
        self.assertTrue(data_regressed(self.full, {"main": unit(99, 99, 99)}))
        self.assertTrue(data_regressed(self.full, {"main": unit(101, 100, 100)}))


if __name__ == "__main__":
    unittest.main()
