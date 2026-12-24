# Project-X

**Compile and run a single C++ file from the terminal, then see how long it ran and how much memory it used.**

Project-X provides the `bl` command. It calls Clang, reports compiler errors, and identifies programs that terminate through signals such as `SIGSEGV`. The current v0.1.0 implementation targets macOS.

[Quick start](#quick-start) · [Commands](#commands) · [Reading the measurements](#reading-the-measurements) · [C++ functions and headers](CPP_REFERENCE.md)

## Quick start

Use a Mac with a C++23-capable compiler, CMake 3.20 or later, and `clang++` on your `PATH`. Ninja is optional. The examples below use a single-configuration build.

```bash
git clone https://github.com/AravSrivastava/Project-X.git
cd Project-X
cmake -S . -B build
cmake --build build
./build/bl --help
./build/bl run examples/hello.cpp --std=20 -O2
```

CMake builds the tool itself. The `--std` option selects the language standard for the file you give to `bl`.

## Commands

| From the repository root | What happens |
| --- | --- |
| `./build/bl build examples/hello.cpp` | Creates a persistent executable at `./hello`. Run it separately with `./hello`. |
| `./build/bl run examples/hello.cpp` | Builds in a unique temporary directory, runs the program and cleans up the directory on normal scope exit. |
| `./build/bl run examples/memory.cpp --stats` | Prints the program’s output followed by elapsed time and peak resident memory. |
| `./build/bl --help` | Shows the usage menu. |

Put flags after the source path. Quote paths with spaces, for example `./build/bl run "my examples/demo.cpp"`.

| Option | Accepted values | Default |
| --- | --- | --- |
| Language standard | `--std=17`, `--std=20`, `--std=23` | `--std=23` |
| Optimisation | `-O0`, `-O1`, `-O2`, `-O3` | `-O0` |
| Statistics | `--stats` displays measurements for `run` | Off |

The input must be a regular file with a lowercase `.cpp` extension. The CLI passes one source file to Clang. For a multi-file project, use its own build system.

> [!IMPORTANT]
> Run only code you trust. The temporary directory holds the executable. The program inherits your permissions and current working directory. Files it writes there can persist after the session ends. The `build` command can overwrite an existing output with the same stem.

## Reading the measurements

```bash
./build/bl run examples/memory.cpp --stats -O0
```

Example from an Apple Silicon run, with units rounded for readability:

```text
42
Execution time: 2562.39 ms
Peak memory: 39.86 MiB
```

- **Elapsed time** starts after compilation and includes launching the child, time spent sleeping or waiting, and collecting the result. The memory example sleeps for two seconds.
- **Peak memory** is the maximum resident set size (RSS) reported for the program through `wait4`. It includes more than the vector’s storage. It cannot identify individual allocations or leaks.

### Why a program that prints 42 can use 40 MiB

In the memory example, changing just the vector initialiser changed the observed peak RSS at `-O0`.

| Initialiser | Elements | Last value | Observed peak RSS |
| --- | ---: | ---: | ---: |
| `std::vector<int> nums{10'000'000, 42}` | 2 | 42 | 1.69 MiB |
| `std::vector<int> nums(10'000'000, 42)` | 10,000,000 | 42 | 39.86 MiB |

Braces supply two values. Parentheses select the count-and-value constructor. With four-byte integers, the second vector holds about 38.15 MiB of elements. Exact RSS and timing vary between runs.

## Exit status and diagnostics

Check `echo $?` immediately after running a command in Bash or zsh.

| Outcome | Behaviour |
| --- | --- |
| Missing file, invalid command or unsupported flag | Prints a diagnostic and returns `1`. |
| Compilation fails | Returns the compiler process result and skips execution. |
| Program exits normally | Returns the program’s exit code, including nonzero codes. |
| Signal terminates the program | Reports the signal and returns `128 + signal number`. |

On macOS, a process killed by `SIGSEGV` and a program that deliberately returns `139` can produce the same shell status. Project-X distinguishes them using the child’s wait status. It names `SIGSEGV`, `SIGABRT`, `SIGFPE` and `SIGILL`. It does not locate the faulting line.

## Quick checks

Run these from the repository root after building. The last command intentionally passes an invalid flag.

```bash
./build/bl --help
./build/bl run examples/hello.cpp
./build/bl run examples/memory.cpp --stats -O0
./build/bl run examples/hello.cpp --std=99
echo "$?"  # Expect 1
```

The v0.1 development checks covered 26 exit-code cases. Exit codes alone cannot verify the diagnostic wording, measurements or cleanup. For a cleanup check, run `hello.cpp` in a directory without a pre-existing `hello` binary and confirm that `run` leaves no executable there.

## Implementation and roadmap

| Component | Responsibility |
| --- | --- |
| `ArgumentParser`, `Command`, `FileStatus`, `Config` | Parse flags, validate the input and store settings. |
| `Compiler` | Build the argument list for Clang and select the output path. |
| `Process` | Launch a child and collect exit status, signal and resource usage. |
| `Session` | Own a unique temporary directory for each `run`. |
| `main.cpp` | Dispatch commands, measure elapsed time and report results. |

The next planned milestone is a debugger-backed view of variables and addresses at each stop. Longer-term goals include vector storage diagrams, snapshot comparisons and explanations for memory changes. These features are still planned.

For a walkthrough of the code, see the [function and header reference](CPP_REFERENCE.md).
