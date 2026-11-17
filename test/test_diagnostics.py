"""Regression checks for CLI errors and incomplete equations (Python 3)."""

import ctypes
import os
from pathlib import Path
import subprocess
import sys
import unittest


EXE = str(Path(sys.argv.pop(1)).resolve())
if os.name == "nt":
    # Inherited by our children; keep regressions from opening crash dialogs.
    ctypes.windll.kernel32.SetErrorMode(0x0001 | 0x0002 | 0x8000)


class DiagnosticsTests(unittest.TestCase):
    def render(self, source="", argv=()):
        result = subprocess.run(
            [EXE, *argv], input=source.encode("utf-8"),
            stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=3,
        )
        result.stdout.decode("utf-8")
        self.assertFalse([c for c in result.stdout if c < 32 and c not in (9, 10, 13)])
        return result

    def test_help(self):
        for option in ("-h", "--help"):
            for source in ("", "x"):
                for suffix in ([], ["x"]):
                    with self.subTest(option=option, source=source, suffix=suffix):
                        result = self.render(source, [option, *suffix])
                        self.assertEqual(result.returncode, 0)
                        self.assertIn(b"Usage: utftex", result.stdout)
                        self.assertEqual(result.stderr, b"")

    def test_option_errors(self):
        for option in ("-z", "--not-a-real-option", "-l", "--default-font"):
            for source in ("", "x"):
                with self.subTest(option=option, source=source):
                    result = self.render(source, [option])
                    self.assertEqual(result.returncode, 1)
                    self.assertEqual(result.stdout, b"")
                    self.assertIn(b"Error:", result.stderr)

    def test_incomplete_equations(self):
        for source in (
            "x^", "x_", "x^{", "x_{", "x^{abc", "x_{abc", "x^  ",
            r"\frac", r"\frac{1}", r"\sqrt", r"\left", r"\left(x",
            r"\left(\middle", r"\left(\middle|x", r"\left(x\right",
        ):
            with self.subTest(source=source):
                outputs = []
                for _ in range(3):
                    result = self.render(source)
                    self.assertEqual(result.returncode, 1)
                    self.assertIn(b"ERROR:", result.stderr)
                    outputs.append((result.stdout, result.stderr))
                    # Exercise the positional path as well as stdin.
                    positional = self.render(argv=[source])
                    self.assertEqual(positional.returncode, 1)
                    self.assertEqual((positional.stdout, positional.stderr), outputs[-1])
                self.assertEqual(outputs, [outputs[0]] * 3)

    def test_valid_equations(self):
        for source, expected in (
            ("", b"\n"), ("x", b"x\n"), ("x_{}", b"x\n"),
            (r"\frac{}{}", b"\n"), (r"\alpha + \beta", "α+ β\n".encode()),
            (r"\left(x\right)", b"(x)\n"),
            (r"\left(x\middle|y\right)", "(x⎢y)\n".encode()),
            (r"\left(\left[x\right]\right)", b"([x])\n"),
        ):
            with self.subTest(source=source):
                result = self.render(source)
                self.assertEqual(result.returncode, 0)
                self.assertEqual(result.stderr, b"")
                self.assertEqual(result.stdout, expected)


if __name__ == "__main__":
    unittest.main()
