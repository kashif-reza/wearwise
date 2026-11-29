# WearWise
### Offline Smart Wardrobe & Travel Assistant

WearWise is a C++17 terminal application for outfit suggestions, wardrobe management, travel packing, clothing care, and personal style planning. It works offline and stores user data in plain TXT files. It does not require a database, web server, GUI, or external API.

## Quick start on Windows (VS Code)

**You only need a C++17 compiler (g++). You do not need CMake, NMake, or mingw32-make.**

1. Install a MinGW-w64 C++ compiler if g++ is not already installed.
2. Open the extracted project folder in VS Code (the folder containing build.bat).
3. Open Terminal → New Terminal.
4. Check the compiler:

   ```powershell
   g++ --version
   ```

5. Build and run the project with one command:

   ```powershell
   .\run.bat
   ```

   Or build and run separately:

   ```powershell
   .\build.bat
   .\wearwise.exe
   ```

The scripts automatically compile every required source file. Run them from any current directory; they switch to the project folder themselves. Keep the terminal open while using WearWise.

### If PowerShell blocks the batch file

Run it through Command Prompt:

```powershell
cmd /c run.bat
```

### If g++ is not recognized

The compiler is missing or its bin folder is not in Windows PATH. Install MinGW-w64, add its bin directory to PATH, close and reopen VS Code, then check g++ --version again. This is a compiler setup issue, not a WearWise source-code error.

## Terminal home screen

```text
======================================================================
                              WEARWISE
              Offline Smart Wardrobe & Travel Assistant
======================================================================
 Active User: <name> [<group>]
 Situation:   <occasion> | Weather: <season>
======================================================================
  [1] What Should I Wear Today? (Ideas, Closet Match & Outfit Planner)
  [2] My Wardrobe & Outfit History
  [3] Smart Travel Packing Planner
  [4] My Favorites & Purchase Wishlist
  [5] Clothing Care Assistant
  [6] Explore Color Harmonies
  [7] My Profile & Preferences
  [8] AI Virtual Try-On Prompt Generator
  [9] My Wardrobe Insights
  [10] Personal Clothing Size Advisor (Measurements -> Sizes)
  [11] Outfit Rating & Style Feedback (Score 1-10)
  [0] Exit Application
======================================================================
Enter option (0-11):
```

## Feature guide

1. **What Should I Wear Today?** — random style inspiration, wardrobe-based outfit recommendations, and outfit planning.
2. **My Wardrobe & Outfit History** — view/add clothing, update laundry status, and record worn outfits.
3. **Smart Travel Packing Planner** — create a trip, generate a starter packing checklist, and mark items packed.
4. **My Favorites & Purchase Wishlist** — save wardrobe favorites, plan purchases, review estimated cost, and add purchased items to the wardrobe.
5. **Clothing Care Assistant** — fabric care, stain-removal, and everyday maintenance guidance.
6. **Explore Color Harmonies** — browse colour-combination references.
7. **My Profile & Preferences** — view personal style and measurement preferences.
8. **AI Virtual Try-On Prompt Generator** — generate a detailed prompt for an external image-generation tool. WearWise creates prompt text; it does not generate images itself.
9. **My Wardrobe Insights** — review owned, ready-to-wear, and laundry items, plus category and colour summaries.
10. **Personal Clothing Size Advisor** — estimate clothing and shoe sizes from measurements. Results are general estimates, not brand-specific guarantees.
11. **Outfit Rating & Style Feedback** — rate fit, comfort, occasion, weather, colours, and shoes to receive a score from 1 to 10.

## Project layout

```text
WearWise/
├── build.bat                # Windows build script (g++)
├── run.bat                  # Build and launch with one command
├── CMakeLists.txt           # Optional CMake configuration
├── README.md
├── include/                 # Header files and data structures
├── src/                     # C++ implementation files
└── resources/               # Read-only sample and reference text files
```

The source code is split into modules so each feature has a clear responsibility. All modules are compiled together by build.bat.

## TXT data files

Runtime data is stored locally in the project root:

- users.txt — user profile.
- clothing.txt — wardrobe and clothing catalogue.
- colors.txt — colour compatibility rules.
- history.txt — outfit usage history.
- planner.txt — scheduled outfits.
- travel_packing.txt — travel plans and packed-item status.
- favorites.txt — favourite wardrobe item IDs.
- wishlist.txt — planned purchases and status.

Reference data is stored in resources/. Back up your TXT files before replacing or updating the project. The pipe character (|) is used as a field separator; do not enter it inside a value.

## Optional CMake build

The Windows batch scripts are the recommended and simplest way to build this project. CMake is optional and requires a separately installed, correctly configured build toolchain and generator.

## Notes

- WearWise is a local, single-user terminal application.
- Outfit suggestions are rule-based, not live AI recommendations.
- Travel packing quantities are starter estimates and should be adjusted for each trip.
- Follow each garment's care label first; test stain treatments on a hidden area.