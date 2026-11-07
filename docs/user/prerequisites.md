- **[Docs home](../home.md)**

# Prerequisites

Like the lab framework, the code compiled here supports the following architectures:

-   Windows and Linux: `i686`, `x86_64`, `arm64`
-   macOS: `x86_64`, `arm64`

In order to compile and run it, you need the same dependencies as the original framework.

### Environment

- Windows: either one of
    - Visual Studio 2015 Update 3 with `Programming Languages -> Visual C++` checked when installing
    - Visual Studio 2019 or later (2022 preferred) with `Workloads -> Desktop development with C++` checked when installing (this should download and install approximately 8 GB of data, taking more than a few minutes. if your install was very quick, you probably missed this step!)

- Linux: `g++` version 5 or later

- macOS: `clang++` version 4 or later
    - for LLVM/Clang: install [`brew`](https://brew.sh/) then run `brew install llvm`
    - for Apple Clang: install XCode

For Windows, it is recommended that you run the entire project through VS (which is *not* the same as VSCode), however on Linux and macOS you can just use the terminal since VS is not supported.

### Graphics drivers

Use the following steps as a guideline. Detailed instructions differ across manufacturers and operating systems, and are ***not*** covered here.

-   Update the drivers for your integrated graphics processor (for example, Intel Graphics XXXX)
-   Update the drivers for your dedicated graphics card, if your computer has one:
    -   for Nvidia cards: https://www.nvidia.com/Download/index.aspx
    -   for AMD cards: https://www.amd.com/en/support

Not updating your drivers may result in the project not working, or displaying a white screen.

### Libraries

On Linux and macOS, some open-source libraries need to be installed manually:

- Linux: run one of the following scripts as superuser
    - Debian (Ubuntu): `./tools/deps-ubuntu.sh`
    - Red Hat (Fedora): `./tools/deps-fedora.sh`
    - Arch (x86_64): `./tools/deps-arch.sh`

- macOS: install [`brew`](https://brew.sh/) then run `./tools/deps-macos.sh`


### Build tools

This project uses [CMake ***3.16***][ref-cmake] or newer to create a Makefile on Linux and macOS, and a VS project on Windows.

- Windows: go to the [CMake downloads page][ref-cmake-dl] and install the latest version of the file called `cmake-<VERSION>-windows-x86_64.msi`

- Linux: install `cmake` through your distro's package manager and check its version with `cmake --version`.
    - if it's the minimum required, you're all set! :)
    - otherwise, run `./tools/install-cmake.sh && ~/.profile` in a terminal

- macOS: run `brew install cmake`

After installation, run `cmake --version` to check that it's in your `PATH` environment variable. This should happen automatically, but if it didn't, just add it manually. Instructions on how to add an executable to your `PATH` differ across operating systems and are ***not*** covered here.


[ref-cmake]:            https://github.com/Kitware/CMake/
[ref-cmake-dl]:         https://github.com/Kitware/CMake/releases/