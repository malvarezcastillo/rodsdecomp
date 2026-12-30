import subprocess
import sys
from pathlib import Path


# Usage: link.py <output> <linker command>
# The linker only warns if the linker script leaves out a section that the code uses, and then writes a wrong address.
# The links of this project have no warnings, so any message is an error.
output, *command = sys.argv[1:]
result = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
if result.returncode or result.stdout.strip():
    sys.stderr.buffer.write(result.stdout)
    Path(output).unlink(missing_ok=True)
    exit(result.returncode or 1)
