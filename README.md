# OpenGLApp

A 2D OpenGL renderer written in C++17 with SDL3. It shows a scrolling parallax star background and animated sprites (sprite sheets with transparent magenta, orthographic projection, per-sprite transforms and rotation).

Press `ESC` or close the window to quit.

## Installing Prerequisites (Once per Computer)

### Windows

- **Visual Studio Community**: install the "Desktop Development with C++" workload.
  (If CMake doesn't appear as installed, install it from [cmake.org/download](https://cmake.org/download), choosing "Add CMake to the system PATH" during installation.)
- **Git**: [git-scm.com](https://git-scm.com)

### macOS

```bash
xcode-select --install
brew install cmake pkg-config
```

### Check that Git and CMake are installed

```bash
git --version
cmake --version
```

## Generate the Project and Build

### Windows

Open a terminal in the project's root directory and run:

```bash
cmake --preset vs2026
cmake --build --preset vs2026
```

### macOS

```bash
cmake --preset xcode
cmake --build --preset xcode
```

**Commands information**

- `cmake --preset vs2026` (or `xcode`) generates the project.
- `cmake --build --preset vs2026` (or `xcode`) builds the executable.

> **Note:** the first time you generate the project, the libraries are downloaded and compiled. This can take several minutes.

## Run

The build copies the `assets/` folder next to the executable, and the program loads its images with relative paths such as `assets/background.jpg`. Run the executable from its own folder so those paths are found.

### Windows (PowerShell)

```powershell
cd build-vs\Debug
.\OpenGLApp.exe
```

You can also open `build-vs\OpenGLApp.sln` in Visual Studio and press **F5**.

### macOS (Terminal)

```bash
cd build-xcode/Debug/
./OpenGLApp
```

You should see a window with a scrolling star background and the animated sprites on top of it.