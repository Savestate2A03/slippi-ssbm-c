# Slippi SSBM C

## Project Slippi
This repository is part of the Project Slippi ecosystem. For more information about all of the Project Slippi
projects, visit https://github.com/project-slippi/project-slippi.

## Table of Contents
* [Intro](#intro)
* [Build Instructions](#build-instructions)
   + [Setting up Visual Studio Code](#setting-up-visual-studio-code)
   + [Build Script](#build-script)
* [Output](#output)
* [Testing](#testing)
* [Coding Conventions](#coding-conventions)
* [Important Files and Folders](#important-files-and-folders)


## Intro
This project is home to the m-ex supported C code that is packaged with Slippi in order to make it work. It includes
configurations for Visual Studio Code to assist in its development / packaging.

## Build Instructions

In order to build this project you will need to first set up [devkitPro](https://devkitpro.org/wiki/Getting_Started)
with the GameCube/Wii packages. Make sure to install it to the default directory (`C:\devkitPro`) otherwise `./m-ex/MexTK/MexTK.exe` will fail to find the required binaries used during compilation.

### Setting up Visual Studio Code

First, make sure you have the [C/C++](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools) and
[C/C++ DevTools](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpp-devtools) extensions installed as
they provide Intellisense/autocomplete capabilities when working within this project.

Then, copy the project settings:
1. Create the directory `.vscode` in the root of this repository
2. Copy `c_cpp_properties.json`, `settings.json`, and `tasks.json` from `VSCode Configurations` into `.vscode`

You can adjust the contents of these files if you'd like after moving them in to `.vscode` as they are just templates.

### Build Script

From within Visual Studio Code, pressing Press `Ctrl + Shift + B` will initate a build.

This runs `./build-gcc.sh` in devkitPro's MSYS2 bundled bash which gives it access to the `powerpc-eabi` toolchain.
A panel will pop up when doing so that reveals the build script status and any problems the compiler may have run into.

## Output

Upon successful compilation, two files will be placed in the `./output` folder: `GameSetup.dat` and `SlippiCSS.dat`.
These two files are bundled with Slippi Dolphin which are normally found in `%APPDATA%\Slippi Launcher\netplay\Sys\GameFiles\GALE01`.

## Testing

Testing the build is just replacing the files that come with a Slippi installation.

1. Back up the `GameSetup.dat` and `SlippiCSS.dat` that came with your Slippi Dolphin installation
2. Overwrite these with versions that you built in this project.

If you need to do debugging, use `OSReport(...)` to log variables/information in Dolphin.

## Coding Conventions

This project uses `clang-format` to keep formatting conventions consistent throughtout the codebase.

1. Open the repo folder Git Bash
2. Run `./clang-format.sh` with either `--dry-run` or `--apply`.
   - `--dry-run` only outputs formatting errors without making changes
   - `--apply` applies formatting fixes

As long as you installed the [C/C++](https://marketplace.visualstudio.com/items?itemName=ms-vscode.cpptools) extension for Visual Studio Code as detailed earlier, it should find the extension's bundled `clang-format.exe` and use it for
formatting the codebase.

Make sure to use this before submitting any pull requests!

## Important Files and Folders

<table>
   <tr>
      <th>Path</th>
      <th>Description</th>
   </tr>
   <tr>
     <td><code>./melee.link</code></td>
     <td>
         Table of static offsets to functions and data inside of melee that `MexTK.exe` references when linking build
         objects. References to these still need to be declared as `extern` in the codebase to use them.<br/>
         <small>
            <em>
               Examples can be found in <code>R13.h</code> and most of the declerations in
               <code>./m-ex/MexTK/include</code>
            </em>
         </small>
      </td>
   </tr>
   <tr>
      <td><code>./m-ex/**/*</code></td>
   <td>
      A trimmed-down version of <a href="https://github.com/akaneia/m-ex">m-ex</a> which provides a lot of the data
      structures and functions for SSBM that we call from within this codebase. Manually merge in what is needed from
      the upstream repo if it's currently missing something you need from it.
   </td>
   </tr>

<!-- ROW TEMPLATE
   <tr>
   <td><code>Path</code></td>
   <td>
      Description
   </td>
  </tr>
-->

</table>
