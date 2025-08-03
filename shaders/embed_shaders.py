#!/usr/bin/env python3
"""
Embed text files as C++ string_view constants using a single format string.
Takes input files as command line arguments.
"""

import sys
from pathlib import Path

header_tmpl = """#include <string_view>

namespace Sources {{

{variables}

}} // namespace Sources
"""


def filename_to_variable(filename: str):
    """Convert filename to C++ variable name (dots and lowercase to underscores and uppercase)."""
    return "_".join([word.upper() for word in filename.split(".")])


if len(sys.argv) < 2:
    print(f"Usage: {sys.argv[0]} <file1> [file2] [file3] ...", file=sys.stderr)
    sys.exit(1)

input_files = [Path(arg) for arg in sys.argv[1:]]

# Collect file data
file_contents = []
for filepath in input_files:
    if not filepath.exists():
        print(f"Warning: File not found: {filepath}", file=sys.stderr)
        sys.exit(1)

    if filepath.is_dir():
        print(f"Warning: Skipping directory: {filepath}", file=sys.stderr)
        continue

    var_name = filename_to_variable(filepath.name)

    try:
        content = filepath.read_text(encoding="utf-8")
        file_contents.append((var_name, content))
    except UnicodeDecodeError:
        print(
            f"Warning: Could not read {filepath} as UTF-8, skipping",
            file=sys.stderr,
        )
    except Exception as e:
        print(f"Warning: Error reading {filepath}: {e}", file=sys.stderr)

# Generate all variable declarations
variable_declarations = []
for var_name, content in file_contents:
    variable_declarations.append(
        f'constexpr std::string_view {var_name} = R"(\n{content}\n)";'
    )

# Single format string for the entire output
output = header_tmpl.format(variables="\n\n".join(variable_declarations))

print(output, end="")
