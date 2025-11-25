# evt2log

evt2log is a small Windows utility written in modern C++ that converts Windows Event Log files (`.evtx`) into plain text or a self-contained HTML log viewer.

Key features:
- Read `.evtx` files and stream parsed events.
- Output plain text lines suitable for piping or further processing.
- Generate a single HTML file that embeds log data and a small viewer for filtering and browsing.

This repository contains the source and CMake build files used to produce the `evt2log` executable.

**Important:** This tool uses the Windows Event Log API and must be built and run on Windows.

**Repository layout**
- `src/app/` - small command-line app and CLI helper.
- `src/evtx/` - code that opens and parses `.evtx` files using the Windows API.
- `build/` - example CMake build output (not required in source).

Prerequisites
- Windows 10/11 or compatible version with Event Log APIs.
- A C++17 (or newer) toolchain that targets Windows (MSVC is recommended).
- CMake 3.15+ to configure and generate the build files.

Building

1. Create a build directory and configure with CMake (PowerShell example):

```powershell
mkdir build
cd build
cmake -S .. -B . -G "Ninja"
cmake --build . --config Release
```

2. The produced executable will be located in a configuration subfolder, for example:

```powershell
.
# Release build
.
# Or from within the provided sample build layout:
build\Debug\evt2log.exe
```

Usage

Basic usage prints plain text log output to stdout:

```powershell
evt2log -i path\to\events.evtx
```

To create an HTML viewer file specify an output file ending with `.html`:

```powershell
evt2log -i path\to\events.evtx -o output.html
```

Command-line options
- `-h, --help` : Print help message.
- `-i, --input` : Input `.evtx` file path (required).
- `-o, --output` : Output file path. If the value ends with `.html` an HTML viewer will be generated; otherwise output is sent to stdout.

Examples

- Dump to the console and pipe to `less`:

```powershell
evt2log -i "C:\path\to\System.evtx" | Out-Host
```

- Generate an interactive HTML viewer and open it in your browser:

```powershell
evt2log -i "C:\path\to\Application.evtx" -o logs.html
Start-Process logs.html
```

Internals (brief)
- `src/evtx/evtx_file.*` opens the `.evtx` file with `EvtQuery` and iterates events using `EvtNext`.
- `src/evtx/evtx_log.*` formats events either as plain text (`format_plain`) or as JSON-like entries used by the embedded HTML viewer (`format_json`).
- `src/app/app.*` implements a tiny CLI parsing helper used by `main.cc`.

Notes and limitations
- This project only supports Windows because it links to Windows Event Log APIs (`winevt`).
- Binary is not signed; be cautious when sharing log files that might contain sensitive information.
- The HTML viewer embeds log data inline (not recommended for extremely large logs due to file size).

Contributing
- Contributions are welcome. Please open issues or pull requests with focused changes.

License
- No license file is included in this repository. Add a license file if you intend to publish or accept contributions under a specific license.

Contact
- Original author listed in the source: `Calvin,Zhu <xueling.zhu@philips.com>`
