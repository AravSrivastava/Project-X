# Project-X · C++ function and header guide

[Back to the README](README.md) · [Project functions](#project-functions) · [Arguments](#arguments-and-strings) · [Files](#files-and-sessions) · [Processes](#running-a-process) · [Signals](#reading-the-result) · [Statistics](#time-and-memory) · [Header checklist](#header-checklist)

Start with one command and follow it through the v0.1 code. The examples focus on the operations used by Project-X and its practice programs. Snippets illustrate individual steps. The standard library, operating system calls and project functions have different headers.

```bash
./build/bl run examples/hello.cpp --std=20 -O2 --stats
```

## Project functions

Read the files in this order. Each row names the declaration to look for and explains who uses the result.

| Function or type | Declaration | Role |
| --- | --- | --- |
| `main(int argc, const char* argv[])` | Defined in `src/main.cpp` | Entry point. Makes a configuration, dispatches the command and returns a status to the shell. |
| `printHelp()` | Defined in `src/main.cpp` | Writes the usage menu when the user requests `--help`. |
| `Config::Config()` | `Config.hpp` | Sets defaults for the command, source path, standard, optimisation and statistics flag. |
| `bool parseArguments(int, const char**, Config&)` | `ArgumentParser.hpp` | Fills the caller’s configuration. Returns `false` for a rejected command line. |
| `Command parseCommand(std::string_view)` | `Command.hpp` | Maps a word to `run`, `build`, `help` or `unknown`. |
| `FileStatus validateFile(const std::filesystem::path&)` | `FileStatus.hpp` | Distinguishes missing files, non-regular paths, unsupported extensions and valid inputs. |
| `Session::Session()` | `Session.hpp` | Creates a private temporary directory. Construction fails if the directory cannot be created. |
| `Session::getDirectory() const` | `Session.hpp` | Returns a const reference to the session’s path. Copy it if you need the path value after the object dies. |
| `int Compile(const Config&, const std::filesystem::path&)` | `Compiler.hpp` | Builds the Clang argument list and returns the compiler child’s exit code. |
| `ProcessResult executeProcess(std::vector<std::string>)` | `Process.hpp` | Launches the requested command and collects its exit code, terminating signal and peak RSS. |
| `Session::~Session()` | `Session.hpp` | Attempts to remove the session directory and its contents on scope exit, including an early return. |

### Trace one run

1. `parseArguments` records `run`, the source path, `"20"`, `"2"` and `true`.
2. `main` constructs a `Session`. It joins the directory with the source stem to get an executable path.
3. `Compile` calls `executeProcess` with the compiler arguments. The first child runs Clang.
4. A nonzero compiler result ends the run. Otherwise, `main` starts the timer and calls `executeProcess` again. The second child runs the new executable.
5. The parent stops the timer and uses the **second** result for diagnostics and measurements. It returns the program’s status. The session destructor runs as the scope closes.

**Why two children?** A successful `execvp` replaces the calling program. Keeping the parent alive lets it wait for compilation, decide whether to launch the executable and report the result.

## Arguments and strings

For the command above, `argc` is 6. The shell passes each word as a separate string. Quotes keep a filename containing spaces together.

| Index | Value | Use |
| ---: | --- | --- |
| 0 | `./build/bl` | Program name |
| 1 | `run` | Command |
| 2 | `examples/hello.cpp` | Input file |
| 3 | `--std=20` | Standard |
| 4 | `-O2` | Optimisation |
| 5 | `--stats` | Enable reporting |
| 6 | `nullptr` | End marker, excluded from `argc` |

Check `argc >= 2` before reading a command and `argc >= 3` before reading a filename. Check the latter only for commands that need a file.

| C++ operation | Header | Meaning in this project |
| --- | --- | --- |
| `std::string_view arg = argv[i]` | `<string_view>` | Borrows a character sequence. The original characters must remain alive. |
| `arg == "--stats"` | `<string_view>` | Compares the characters. Comparing two raw character pointers with `==` compares addresses. |
| `arg.starts_with("--std=")` | `<string_view>` | Tests the prefix. Available since C++20. |
| `arg.substr(6)` | `<string_view>` | Returns a view starting at index 6. For `--std=20` the result is `"20"`. An index equal to the length gives an empty view. |
| `arg.substr(2)` | `<string_view>` | Removes the two-character prefix in `-O2`, leaving `"2"`. Validate the entire suffix. |
| `std::string` assignment from a view | `<string>` | Stores an owned copy in `Config` so it can outlive the view. |
| `"-std=c++" + config.cppStandard_` | `<string>` | Concatenates a literal and an owned string to create one compiler argument, such as `-std=c++20`. |
| `str.data()` | `<string>` | On a mutable string, returns a writable `char*` since C++17. The string owns the characters. |
| `str.c_str()` | `<string>` | Returns a null-terminated `const char*`. Useful for read-only APIs. It cannot directly populate a `char*` array. |

The CLI spelling `--std=20` becomes Clang’s `-std=c++20`. The optimisation flag uses a capital letter O followed by a digit.

## Files and sessions

The following examples use `namespace fs = std::filesystem;` in a source file. The alias is shorthand. It creates no filesystem objects.

| Operation | Header | Result |
| --- | --- | --- |
| `fs::path filepath = argv[2]` | `<filesystem>` | Represents the supplied path. Construction alone does not check the disk. |
| `fs::exists(filepath)` | `<filesystem>` | Checks whether the path resolves to an existing filesystem entry. |
| `fs::is_regular_file(filepath)` | `<filesystem>` | Tests whether the target is a regular file. A directory fails this check. |
| `filepath.extension()` | `<filesystem>` | Returns a path containing the final extension, including the dot, such as `.cpp`. |
| `filepath.filename()` | `<filesystem>` | Returns the last path component. For `examples/hello.cpp` this is `hello.cpp`. |
| `filepath.stem()` | `<filesystem>` | Removes the final extension from the filename. For `examples/demo.test.cpp` the stem is `demo.test`. |
| `directory / filepath.stem()` | `<filesystem>` | Joins paths. Here the right side is a filename, giving a path inside the session. |
| `filepath.string()` | `<filesystem>` | Returns an owned `std::string` for the compiler’s argument vector. |
| `fs::temp_directory_path()` | `<filesystem>` | Locates the system temporary directory. Multiple sessions can use the same parent. |
| `::mkdtemp(pattern.data())` | `<stdlib.h>` on macOS | Creates a unique directory, modifies the template in place and returns a pointer to the resulting path. Failure returns `nullptr`. |
| `std::runtime_error(...)` | `<stdexcept>` | Constructs an exception describing a failed operation. `throw` transfers control to an exception handler if one exists. |
| `fs::remove_all(directory_, ec)` | `<filesystem>` | Recursively removes the owned directory and its contents. The error-code overload reports filesystem failures through `ec`. |
| `std::error_code`, `ec.message()` | `<system_error>` | `if (ec)` tests for failure. `message()` returns a readable description. |

### What RAII protects

```cpp
Session session;
auto executable = session.getDirectory() / config.filepath_.stem();
int result = Compile(config, executable);
if (result != 0) return result;
```

The local `session` owns the temporary directory. Returning early still calls the destructor. Deleting the copy constructor and copy assignment operator prevents two objects from accidentally taking responsibility for the same directory. Forced termination of the parent can bypass cleanup.

Use a writable template ending in six X characters, such as `ProjectX-XXXXXX`. The constructor should store only the successfully created path. Never pass the shared system temporary directory to `remove_all`. The session manages the executable’s location and does not change the child’s working directory.

## Running a process

### Turn strings into an argument array

```cpp
std::vector<std::string> arguments{"clang++", "--version"};
std::vector<char*> args;
for (auto& word : arguments) {
    args.push_back(word.data());
}
args.push_back(nullptr);
```

| Operation | Header | What it does |
| --- | --- | --- |
| `arguments.empty()` | `<vector>` | Detects a missing command before indexing element zero. |
| `arguments.size()` | `<vector>` | Counts elements. The final valid index of a nonempty vector is `size() - 1`. |
| `args.push_back(value)` | `<vector>` | Appends a pointer, then finally the null pointer that marks the end. |
| `args[0]` | `<vector>` | Retrieves the executable name as a `char*`. Indexing is unchecked. |
| `args.data()` | `<vector>` | Returns a pointer to the first stored pointer. With `std::vector<char*>` this is `char**`. |
| `nums.back()` | `<vector>` | Returns a reference to the last element. The vector must be nonempty. |

**Why `auto&` matters.** With `auto word`, each iteration creates a copy. The pointer to that copy’s characters can dangle at the end of the iteration. With `auto& word` it refers to a string in `arguments`. Keep that vector and its strings unchanged until `execvp` uses them.

### Launch and wait

| Function | Header | Success and failure |
| --- | --- | --- |
| `fork()` | `<unistd.h>` | Returns the child PID to the parent, zero in the child, or `-1` on failure. Either process may run first. |
| `getpid()`, `getppid()` | `<unistd.h>` | Return the caller’s actual PID and its current parent’s PID. Useful in the practice examples. |
| `execvp(args[0], args.data())` | `<unistd.h>` | Replaces the child’s program while keeping its PID. Searches `PATH` when the name has no slash. Returns `-1` only on failure. |
| `std::perror("execvp failed")` | `<cstdio>` | Writes a message plus the current `errno` description to standard error. Call it immediately after the failure. |
| `_exit(1)` | `<unistd.h>` | Ends the child after failed execution without running inherited C++ destructors or flushing inherited user-space streams. |
| `waitpid(pid, &status, 0)` | `<sys/wait.h>` | Waits for the chosen child and writes encoded termination information. Returns the child PID on success or `-1` on failure. |
| `wait4(pid, &status, 0, &usage)` | `<sys/wait.h>` and `<sys/resource.h>` | Also fills a `struct rusage`. Project-X uses this BSD interface for resource reporting. |
| `sleep(2)` | `<unistd.h>` | Suspends the calling thread for up to two seconds unless interrupted. The memory example uses it to make elapsed time visible. |

A compiler command name such as `clang++` uses the search path. A path such as `./hello` or the absolute session executable path goes directly to that location. Pass each option separately. An argument containing spaces stays one argument without embedding shell quotes.

If `wait4` fails, skip both the status macros and resource fields. A future reliability improvement is retrying when `errno == EINTR` (`<cerrno>`). The present fallback `{1, 0}` leaves the remaining aggregate field zero-initialised.

## Reading the result

Include `<sys/wait.h>` for these **macros**. Decode the encoded `status` only after a successful wait.

| Test | If true, read | Meaning |
| --- | --- | --- |
| `WIFEXITED(status)` | `WEXITSTATUS(status)` | The child exited normally. A normal exit can still have a nonzero code. |
| `WIFSIGNALED(status)` | `WTERMSIG(status)` | A signal terminated the child. The extracted number identifies the signal. |

Project-X uses `ProcessResult` in the order `exitCode`, `signal`, `peakMemory`. This order matters for brace initialisation.

```cpp
if (WIFEXITED(status)) {
    return {WEXITSTATUS(status), 0, usage.ru_maxrss};
}
if (WIFSIGNALED(status)) {
    int signal = WTERMSIG(status);
    return {128 + signal, signal, usage.ru_maxrss};
}
```

| Child behaviour on macOS | `exitCode` | `signal` | What the CLI knows |
| --- | ---: | ---: | --- |
| `return 42` | 42 | 0 | The program chose exit code 42. |
| `return 139` | 139 | 0 | The program chose exit code 139. |
| `std::raise(SIGSEGV)` with default handling | 139 | 11 | A signal terminated the process. |

`std::raise` and the signal constants come from `<csignal>`. `SIGSEGV` indicates a segmentation violation, `SIGABRT` an abort, `SIGFPE` an arithmetic exception and `SIGILL` an illegal instruction. Raising a signal deliberately tests the reporting path. It does not establish the cause of a real crash.

## Time and memory

| Expression | Header | Interpretation |
| --- | --- | --- |
| `std::chrono::steady_clock::now()` | `<chrono>` | Captures a monotonic time point. Take one before launching the program and one after it returns. |
| `end - start` | `<chrono>` | Produces a duration. Taking both timestamps after compilation excludes compiler time. |
| `std::chrono::duration<double, std::milli>(end - start).count()` | `<chrono>`, `<ratio>` | Converts the duration to fractional milliseconds and extracts the number. |
| `usage.ru_maxrss` | `<sys/resource.h>` | Peak resident set size. The field is in bytes on macOS and KiB on Linux. |
| `std::cout`, `std::cerr`, `operator<<` | `<iostream>` | Stream output and diagnostics. If statistics share stdout with program output, both appear in redirected output. |
| `std::fixed`, `std::setprecision(3)` | `<ios>`, `<iomanip>` | Optional formatting for three digits after the decimal point. These settings persist on the stream. |

For macOS, `peakMemory / (1024.0 * 1024.0)` converts bytes to MiB without discarding the fractional part. Divide Linux’s KiB value by `1024.0` if adding Linux support. A fallback zero after a launch or wait failure means there was no usable measurement.

### A bug worth remembering

```cpp
std::vector<int> a{10'000'000, 42}; // Two elements
std::vector<int> b(10'000'000, 42); // Ten million copies of 42
```

Both `a.back()` and `b.back()` yield 42. Check `size()` to see the difference. The element storage of `b` is about 38.15 MiB with four-byte integers. RSS also includes other resident pages. A peak value alone cannot reveal which objects consumed memory.

## Header checklist

Include the headers that directly declare the names you use. A source file may compile accidentally because another header includes them today.

| File | Direct dependencies to check |
| --- | --- |
| `Command.hpp` | `<string_view>` |
| `FileStatus.hpp` | `<filesystem>` |
| `Config.hpp` | `"Command.hpp"`, `<filesystem>`, `<string>` |
| `ArgumentParser.hpp` | `"Config.hpp"` |
| `ArgumentParser.cpp` | `"ArgumentParser.hpp"`, `"Command.hpp"`, `"FileStatus.hpp"`, `<filesystem>`, `<string_view>`, `<iostream>` |
| `Compiler.hpp` | `"Config.hpp"`, `<filesystem>` |
| `Compiler.cpp` | `"Compiler.hpp"`, `"Process.hpp"`, `<string>`, `<vector>` |
| `Process.hpp` | `<string>`, `<vector>` |
| `Process.cpp` | `"Process.hpp"`, `<unistd.h>`, `<sys/wait.h>`, `<sys/resource.h>`, `<cstdio>`, `<string>`, `<vector>` |
| `Session.hpp` | `<filesystem>` |
| `Session.cpp` | `"Session.hpp"`, `<filesystem>`, `<stdlib.h>`, `<string>`, `<stdexcept>`, `<system_error>`, `<iostream>` |
| `main.cpp` | Project headers for the types and functions above, plus `<chrono>`, `<ratio>`, `<csignal>`, `<iostream>` and `<string>` when using a string for help text |

### Why an include can still produce a linker error

The header declares `executeProcess`. The compiled definition comes from `Process.cpp`. For an example with its own `main`, link those two files together. Do not include the implementation file in the test.

```bash
clang++ -std=c++23 -Iinclude -c src/Process.cpp -o Process.o
clang++ -std=c++23 -Iinclude -c examples/testProcess.cpp -o testProcess.o
clang++ Process.o testProcess.o -o testProcess
./testProcess
```

These commands assume the standalone practice file exists. `-Iinclude` adds a header search directory, `-c` creates an object file and `-o` names the output. If only the implementation changes, rebuild its object and relink. If you change a declaration, rebuild affected callers too. The declaration and definition must match, including `const` on referenced types.

## Check your understanding

1. Why can the parent still print statistics after the child calls `execvp`?
2. Why is the child’s PID different from the zero returned by `fork` in that child?
3. If the compiler exits with code 2, should `run` start the executable?
4. Why can two programs with shell status 139 produce different diagnostics?

<details>
<summary>Answers</summary>

1. The child replaces its own program. The parent continues and collects the result.
2. Zero tells the child which branch to take. `getpid()` returns its process ID.
3. No. Every nonzero compiler result stops the run.
4. One program can deliberately return 139. Another can die from signal 11. The wait macros distinguish those outcomes.

</details>

## Further reading

- [C++ vector constructors](https://en.cppreference.com/w/cpp/container/vector/vector.html)
- [C++ filesystem library](https://en.cppreference.com/w/cpp/filesystem.html)
- [C++ steady clock](https://en.cppreference.com/w/cpp/chrono/steady_clock.html)
- [Apple manual for wait, waitpid and wait4](https://developer.apple.com/library/archive/documentation/System/Conceptual/ManPages_iPhoneOS/man2/wait4.2.html)
- On macOS, try `man 2 fork`, `man 3 execvp`, `man 2 wait4` and `man 3 mkdtemp` for your installed system’s documentation.
