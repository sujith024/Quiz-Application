"""Run with Python 3 and GCC on PATH."""
from pathlib import Path
import subprocess
import tempfile
import unittest

MAIN = Path(__file__).resolve().parents[1] / 'main.c'


class QuizTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.folder = Path(self.temp.name)
        self.exe = self.folder / 'quiz.exe'
        subprocess.run(['gcc', '-std=c11', '-Wall', '-Wextra', '-Werror',
                        str(MAIN), '-o', str(self.exe)], check=True)

    def tearDown(self):
        self.temp.cleanup()

    def run_quiz(self, text):
        return subprocess.run([str(self.exe)], input=text, text=True,
                              capture_output=True, cwd=self.folder,
                              timeout=5, check=True).stdout

    def test_full_score(self):
        out = self.run_quiz('1\n00123\nB\nC\nB\nC\nA\n3\n')
        self.assertIn('Final score: 5/5', out)
        self.assertIn('00123 | 5/5', (self.folder / 'results.txt').read_text())

    def test_wrong_answer(self):
        out = self.run_quiz('1\n123\nA\nC\nB\nC\nA\n3\n')
        self.assertIn('Final score: 4/5', out)

    def test_lookup(self):
        self.run_quiz('1\n123\nB\nC\nB\nC\nA\n3\n')
        self.assertIn('Score: 5/5', self.run_quiz('2\n123\n3\n'))

    def test_other_roll(self):
        (self.folder / 'results.txt').write_text('123 | 4/5\n')
        self.assertIn('No result found', self.run_quiz('2\n456\n3\n'))

    def test_multiple_results(self):
        (self.folder / 'results.txt').write_text('123 | 4/5\n123 | 5/5\n')
        out = self.run_quiz('2\n123\n3\n')
        self.assertIn('Score: 4/5', out)
        self.assertIn('Score: 5/5', out)

    def test_no_file(self):
        self.assertIn('No results available', self.run_quiz('2\n123\n3\n'))

    def test_invalid_menu(self):
        self.assertIn('Choose 1, 2 or 3', self.run_quiz('9\n3\n'))

    def test_incomplete_quiz(self):
        self.run_quiz('1\n123\nB\n')
        self.assertFalse((self.folder / 'results.txt').exists())


if __name__ == '__main__':
    unittest.main()
