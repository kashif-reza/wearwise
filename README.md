# WearWise — Offline Smart Wardrobe & Travel Assistant

WearWise is an offline C++17 terminal application for managing a personal wardrobe, planning outfits, preparing travel packing lists, and exploring clothing care and style preferences.

This repository contains the **C++ console edition** of the project. The later web-platform exploration is maintained separately in the private `mysence` repository; the two implementations have different interfaces and technical goals.

## Core Features

- Wardrobe item management using plain-text files.
- Outfit suggestions and outfit planning.
- Travel packing checklist.
- Favorites and purchase wishlist.
- Clothing care and colour harmony references.
- Profile and measurement preferences.
- Clothing size estimation.
- Outfit history and feedback.
- Virtual try-on prompt generation (text prompts only).

## Technology & Constraints

- C++17
- Standard C++ library
- Plain TXT file storage
- Offline-first; no database, web server, or external API required

## Build and Run

A C++17 compiler such as GCC/MinGW is required.

On Windows PowerShell, from the project directory:

```powershell
g++ --version
.\run.bat
```

Alternatively:

```powershell
.\build.bat
.\wearwise.exe
```

## Project Status

Academic/personal software project. The console edition is maintained as a standalone offline implementation.

## Author

[Kashif Reza](https://github.com/kashif-reza)