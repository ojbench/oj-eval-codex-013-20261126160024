"""Compile public and corner tests in temporary directories."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as temp:
    work = Path(temp)
    cases = [(p, p.parent / "answer.txt") for p in sorted((root / "data").glob("*/code.cpp"))]
    cases += [(p, p.with_suffix(".ans")) for p in sorted((root / "corner_data").glob("[123].cpp"))]
    for index, (source, answer) in enumerate(cases):
        folder = work / str(index)
        folder.mkdir()
        text = source.read_text().replace('#include "src.hpp"', '#include "map.hpp"')
        local = folder / "test.cpp"
        local.write_text(text)
        binary = folder / "test"
        subprocess.run(["g++", "-std=c++14", "-O2", "-I" + str(root / "src"),
                        "-I" + str(source.parent), "-I" + str(root / "data"),
                        str(local), "-o", str(binary)], check=True)
        result = subprocess.run([str(binary)], cwd=folder, capture_output=True, text=True, check=True)
        redirected = list(folder.glob("*.out"))
        output = redirected[0].read_text() if redirected else result.stdout
        assert output.split() == answer.read_text().split(), str(source)
        print(str(source.relative_to(root)) + ": passed", flush=True)
