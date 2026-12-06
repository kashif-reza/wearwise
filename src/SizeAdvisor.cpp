#include "WearWiseSystem.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

namespace {
string sizeFromMeasurement(double value, const vector<double>& limits) {
    const vector<string> labels = {"XS", "S", "M", "L", "XL", "XXL"};
    for (size_t i = 0; i < limits.size(); ++i) {
        if (value <= limits[i]) return labels[i];
    }
    return labels.back();
}
// Return a rank for a size string, where XS=0, S=1, M=2, L=3, XL=4, XXL=5.
int sizeRank(const string& size) {
    const vector<string> ordered = {"XS", "S", "M", "L", "XL", "XXL"};
    auto it = find(ordered.begin(), ordered.end(), size);
    if (it == ordered.end()) return 0;
    return static_cast<int>(it - ordered.begin());
}

string sizeByRank(int rank) {
    const vector<string> ordered = {"XS", "S", "M", "L", "XL", "XXL"};
    if (rank < 0) rank = 0;
    if (rank > 5) rank = 5;
    return ordered[static_cast<size_t>(rank)];
}

// Ask for one number, and keep asking until it is a real number
// inside the given range. This is the same pattern the foot-length
// question already used, so the whole menu behaves the same way.
double askNumber(const string& prompt, double minValue, double maxValue) {
    double value = 0.0;
    cout << prompt;
    while (!(cin >> value) || value < minValue || value > maxValue) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please enter a number between " << minValue << " and "
             << maxValue << ": ";
    }
    return value;
}

void showSizeResult(const string& garment, const string& size, const string& reason) {
    cout << "\n  " << left << setw(15) << garment << ": " << size << "\n";
    cout << "  Basis: " << reason << "\n";
}
}

void WearWiseSystem::recommendClothingSizes() {
    cout << "\n======================================================================\n";
    cout << "                 PERSONAL CLOTHING SIZE ADVISOR                       \n";
    cout << "======================================================================\n";
    cout << "Enter your body measurements and I will suggest the size that\n";
    cout << "should fit you, and how long the shirt and trousers should be.\n";
    cout << "Size is decided by chest / waist / hip, not by weight.\n";
    cout << "Height decides length. Weight and height help choose fit.\n";
    cout << "Sizes vary by brand, country, fabric and fit; always compare the\n";
    cout << "seller's own size chart before purchasing. These are starting estimates.\n";

    double chest = user.chestCm;
    double waist = user.waistCm;
    double hip = user.hipCm;
    double shoulder = user.shoulderCm;
    double height = user.heightCm;
    double weight = user.weightKg;

    bool hasSaved = (chest > 0 && waist > 0 && hip > 0 && height > 0);
    if (hasSaved) {
        cout << "\nYour saved measurements (cm / kg):\n";
        cout << "  Chest: " << chest << " | Waist: " << waist
             << " | Hips: " << hip << " | Shoulder: " << shoulder << "\n";
        cout << "  Height: " << height << " cm | Weight: " << weight << " kg\n";
        cout << "\n[1] Use these saved measurements\n";
        cout << "[2] Enter fresh measurements now\n";
        cout << "Choice: ";
        int choice = 1;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = 1;
        }
        if (choice == 2) hasSaved = false;
    } else {
        cout << "\nNo saved measurements found, please enter them now.\n";
    }

    double footLength = 0.0;
    double inseam = 0.0;

    if (!hasSaved) {
        // Fresh measurements: ask for everything the suggestion needs.
        // Chest, waist, hip and shoulder decide the size.
        // Height decides shirt length, sleeve length and trouser length.
        // Weight is recorded and used for the fit note only.
        chest = askNumber("\nChest / Bust circumference in cm: ", 50, 160);
        waist = askNumber("Waist circumference in cm: ", 40, 160);
        hip = askNumber("Hip circumference in cm: ", 50, 170);
        shoulder = askNumber("Shoulder width in cm: ", 25, 70);
        height = askNumber("Height / body length in cm: ", 100, 220);
        weight = askNumber("Weight in kg: ", 20, 200);

        // Keep the new measurements for this session, and save them
        // to the profile file when a profile already exists, so the
        // outfit suggestion and the next size check use them too.
        user.chestCm = chest;
        user.waistCm = waist;
        user.hipCm = hip;
        user.shoulderCm = shoulder;
        user.heightCm = height;
        user.weightKg = weight;
        if (!user.name.empty()) {
            saveUserProfile();
            cout << "\n[SAVED] Measurements saved to your profile.\n";
        } else {
            cout << "\nNote: measurements are used for this check only.\n";
            cout << "Set up a profile in menu 7 to save them.\n";
        }
    }

    footLength = askNumber("\nEnter foot length in cm (heel to longest toe): ", 15, 35);
    inseam = askNumber("Enter preferred trouser inseam in cm (0 if unknown, I will estimate it): ", 0, 120);

    // Approximate generic body-circumference bands; not a brand-specific standard.
    const vector<double> upperLimits = {84, 92, 100, 108, 116};
    const vector<double> lowerLimits = {68, 76, 84, 92, 100};
    const vector<double> shoulderLimits = {38, 42, 46, 50, 54};
    string chestSize = sizeFromMeasurement(chest, upperLimits);
    string shoulderSize = sizeFromMeasurement(shoulder, shoulderLimits);
    // The shirt must fit both the chest and the shoulders:
    // take the larger of the two sizes.
    string upperSize = sizeByRank(max(sizeRank(chestSize), sizeRank(shoulderSize)));
    string lowerWaistSize = sizeFromMeasurement(waist, lowerLimits);
    string lowerHipSize = sizeFromMeasurement(hip, {88, 96, 104, 112, 120});
    string lowerSize = sizeByRank(max(sizeRank(lowerWaistSize), sizeRank(lowerHipSize)));

    // Foot-length ranges are approximate adult unisex EU starting points.
    int euShoe = static_cast<int>(round(footLength * 1.5 + 2.0));
    if (euShoe < 35) euShoe = 35;
    if (euShoe > 48) euShoe = 48;

    // Length suggestions, all from height. These are simple starting
    // estimates: shirt length about 38% of height, sleeve about 34%,
    // trouser inseam about 45% of height when you do not know yours.
    string lengthType = (height < 165) ? "Short length" : (height > 183 ? "Tall / Long length" : "Regular length");
    int shirtLength = static_cast<int>(round(height * 0.38));
    int sleeveLength = static_cast<int>(round(height * 0.34));
    int pantLength = (inseam > 0) ? static_cast<int>(inseam)
                                  : static_cast<int>(round(height * 0.45));
    double waistInches = waist / 2.54;

    cout << "\n---------------- YOUR SIZE RECOMMENDATIONS ----------------\n";
    cout << "Measurements used: chest " << chest << " cm, waist " << waist
         << " cm, hips " << hip << " cm, shoulder " << shoulder
         << " cm, height " << height << " cm, weight " << weight << " kg.\n";
    showSizeResult("Shirts / Tops", upperSize,
                   "chest " + to_string(static_cast<int>(chest)) +
                   " cm gives " + chestSize + "; shoulder " +
                   to_string(static_cast<int>(shoulder)) + " cm gives " +
                   shoulderSize + ". Take the larger one so both fit.");
    showSizeResult("Shirt length", "about " + to_string(shirtLength) + " cm (" + lengthType + ")",
                   "from your height " + to_string(static_cast<int>(height)) +
                   " cm. Check the brand chart for short / regular / tall.");
    showSizeResult("Sleeve length", "about " + to_string(sleeveLength) + " cm",
                   "from your height " + to_string(static_cast<int>(height)) +
                   " cm, shoulder to wrist.");
    showSizeResult("Pants / Jeans", lowerSize,
                   "waist " + to_string(static_cast<int>(waist)) + " cm (" +
                   to_string(static_cast<int>(round(waistInches * 10) / 10.0)) +
                   " in) and hips " + to_string(static_cast<int>(hip)) +
                   " cm; choose the larger fit requirement.");
    showSizeResult("Pant length", to_string(pantLength) + " cm inseam",
                   inseam > 0 ? "your preferred inside-leg measurement."
                             : "estimated from your height, because no inseam was given.");
    showSizeResult("Shoes", "Approx. EU " + to_string(euShoe),
                   "foot length " + to_string(footLength) +
                   " cm. Confirm with the shoe brand's foot-length chart.");
    cout << "\nFit: " << user.preferredFit
         << " | Saved preferred size: " << user.preferredSize << "\n";
    cout << "Weight " << weight << " kg does not change your size - size comes\n";
    cout << "from chest / waist / hip. If you are near the top of a size band,\n";
    cout << "try one size up, especially if you like a relaxed fit.\n";

    cout << "\n---------------- CATALOGUE SIZE CHECK ----------------\n";
    int totalItems = 0;
    for (const auto& item : clothingCatalogue) {
        if (item.category != "Upper" && item.category != "Lower" &&
            item.category != "Footwear" && item.category != "Outerwear") continue;
        if (item.targetGroup != user.targetGroup && item.targetGroup != "Unisex") continue;
        if (item.category == "Footwear") continue; // Catalogue shoe sizes are generic; foot length is the better guide.
        ++totalItems;
    }
    int shown = 0;
    for (const auto& item : clothingCatalogue) {
        if (shown >= 10) break;
        if (item.category != "Upper" && item.category != "Lower" &&
            item.category != "Footwear" && item.category != "Outerwear") continue;
        if (item.targetGroup != user.targetGroup && item.targetGroup != "Unisex") continue;
        string wanted = item.category == "Upper" || item.category == "Outerwear"
                            ? upperSize : (item.category == "Lower" ? lowerSize : "");
        if (item.category == "Footwear") continue; // Catalogue shoe sizes are generic; foot length is the better guide.
        if (wanted.empty()) continue;
        bool available = find(item.sizes.begin(), item.sizes.end(), wanted) != item.sizes.end();
        cout << (available ? "[MATCH] " : "[CHECK] ") << item.name
             << " -> suggested " << wanted << " | listed sizes: ";
        for (size_t i = 0; i < item.sizes.size(); ++i)
            cout << (i ? ", " : "") << item.sizes[i];
        if (!available) cout << " (closest listed size needs checking)";
        cout << "\n";
        ++shown;
    }
    if (totalItems == 0) {
        cout << "No matching catalogue garments found for your profile group.\n";
    } else if (totalItems > shown) {
        cout << "Showing " << shown << " of " << totalItems << " catalogue items.\n";
    }

    cout << "\n---------------- MISSING ESSENTIALS - YOU CAN BUY THESE ----------------\n";
    {
        auto missing = missingEssentials();
        int extraShown = 0;
        for (const auto& item : missing) {
            if (extraShown >= 10) break;
            if (item.category != "Upper" && item.category != "Lower" && item.category != "Outerwear") continue;
            string wanted = item.category == "Lower" ? lowerSize : upperSize;
            bool available = find(item.sizes.begin(), item.sizes.end(), wanted) != item.sizes.end();
            cout << "[BUY IT] " << item.name << " -> suggested " << wanted << " | listed sizes: ";
            for (size_t i = 0; i < item.sizes.size(); ++i)
                cout << (i ? ", " : "") << item.sizes[i];
            if (!available) cout << " (closest listed size needs checking)";
            cout << "\n";
            ++extraShown;
        }
        if (extraShown == 0) cout << "You own all essential Upper / Lower / Outerwear items for your group.\n";
    }

    cout << "\nNote: These are general fit estimates, not medical/body-shape advice.\n";
    cout << "For the best result, compare chest, waist, hip, shoulder and foot length\n";
    cout << "against the exact product's measurement chart.\n";
    cout << "\nPress Enter to return...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}
