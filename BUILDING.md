# Building WinDAS

You don't need WinDAS to read the source. You need your own copy to build it, because Sony's files are not in this repo.

There are two builds. **Most people want the portable one.**

| | Portable version | Exact copy |
|---|---|---|
| Source | `src/` | `matching/src/` |
| Result | A new program that does the same job | A `windas.exe` identical to Sony's |
| Compiler | Visual Studio 2022 | Visual C++ 6.0 with Service Pack 5 |
| HASP dongle check | Left out | Kept, as in the original |

## 1. Get ready (both builds)

1. Use Windows 10 or 11.
2. Download this repo, or clone it with Git. Use a short folder path such as `C:\WinDAS-Decomp`.
3. Install [Python 3](https://www.python.org/downloads/) and tick "Add python.exe to PATH". Then run:

   ```powershell
   python -m pip install pefile
   ```

4. Make the folder `original\windas` inside the repo and copy the contents of your WinDAS program folder into it, so that
   `original\windas\windas.exe` exists. If you have an untouched backup named `windas.exe.bak`, copy that too: it is used first.

   Or let this do it. It takes your WinDAS folder, or a zip that contains one, and checks every file against known hashes:

   ```powershell
   python -I tools\import_original.py C:\path\to\your\windas
   ```

The build only reads these files. Git ignores them, so they are never uploaded.

Run every command below from the repo folder, in PowerShell.

## 2a. Portable version

1. Install [Visual Studio 2022 Build Tools](https://visualstudio.microsoft.com/downloads/) with **Desktop development with
   C++**, and tick **C++ MFC for latest v143 build tools (x86 & x64)**.
2. Build:

   ```powershell
   powershell -ExecutionPolicy Bypass -File src\ui\build.ps1
   ```

The first build takes the dialogs, icons and bitmaps from your `windas.exe`. The program is `build\ui\windas_rebuild.exe`.

To look around without opening a serial port:

```powershell
build\ui\windas_rebuild.exe /noport /root:original\windas
```

Without `/noport` it opens the configured COM port at startup. `/root:` is the folder with WinDAS's data files.

> **Warning:** this version has only been tested against a simulated monitor. Wrong values can leave a real monitor badly
> misadjusted. Back up the monitor's settings first.

## 2b. Exact copy

You need your own Visual C++ 6.0 and its Service Pack 5. They are old Microsoft products and are not included here.

1. Install Visual C++ 6.0. Do **not** install a service pack over it: one step needs the original linker.
2. Copy or extract Service Pack 5 to a folder. You need the folder that contains `SetupSp5.exe`, `vc98` and `os`. You don't
   have to run its setup.
3. Make the compiler folder `C:\VC6SP5` (your installed VC6 is not changed):

   ```powershell
   python -I matching\tools\setup_vc6.py --sp5 C:\SP5
   ```

   If VC6 is not in `C:\Program Files (x86)\Microsoft Visual Studio`, add `--vc6 "<its folder>"` here and in the next step.

4. Build and compare:

   ```powershell
   python -I matching\build.py
   ```

The last line should end in `identical to the original`. The result is `matching\build\windas.exe`.

These parts come from your `windas.exe` instead of from source: the HASP dongle library and its passwords, the resources
(dialogs, icons, text), and the 4-byte link date.

## If something goes wrong

| Message | Meaning |
|---|---|
| `is not the version this source matches` | Your exe is another release or was modified. The exact copy needs SHA-256 `ed95aef64492e49ef7e24b596041217bc27cc4da8e1bfbad01fbbc4a562655e9`. |
| `NOT identical` | Usually a different compiler version. `python -I matching\tools\exe_diff.py` shows where. |
| `Visual Studio with the C++ MFC component was not found` | Add the MFC component in the Visual Studio Installer. |
| `No module named pefile` | Run the `pip install` command in step 1. |

To check all your files: `python -I tools\import_original.py --check`

To check your exe's version:

```powershell
Get-FileHash original\windas\windas.exe
```

## Tests (optional)

The portable core has its own tests, built with MinGW-w64 (`g++` and `mingw32-make` on the PATH):

```powershell
mingw32-make test
```

Without WinDAS's data files most of the tests that need them are skipped, but two message-file tests (`msgfile_*`) fail.
