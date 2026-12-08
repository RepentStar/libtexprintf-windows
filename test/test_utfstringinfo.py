"""Regression checks for utfstringinfo character counts."""

from pathlib import Path
import subprocess
import sys
import unittest


EXE = str(Path(sys.argv.pop(1)).resolve())


class UtfStringInfoTests(unittest.TestCase):
    def test_counts_utf8_codepoints_from_arguments(self):
        result = subprocess.run(
            [EXE, "汉α"], stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=3
        )
        self.assertEqual(result.returncode, 0)
        self.assertIn(b"length in chars: 2\n", result.stdout)

    def test_counts_utf8_codepoints_from_stdin(self):
        result = subprocess.run(
            [EXE], input="汉α".encode("utf-8"),
            stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=3,
        )
        self.assertEqual(result.returncode, 0)
        self.assertIn(b"length in chars: 2\n", result.stdout)


if __name__ == "__main__":
    unittest.main()
