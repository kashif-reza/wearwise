#include "WearWiseSystem.h"
#include "StringUtils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <limits>
#include <vector>
using namespace std;

namespace {
string travelField(string value) {
    replace(value.begin(), value.end(), '|', '/');
    return trim(value);
}

// One suggested thing to pack, shown to the user and saved to the file.
struct PackItem {
    string name;
    string kind;
    int qty;
    string why;
};
}

void WearWiseSystem::travelPackingPlanner() {
    const string fileName = "travel_packing.txt";
    while (true) {
        cout << "\n======================================================================\n";
        cout << "                    SMART TRAVEL PACKING PLANNER                      \n";
        cout << "======================================================================\n";
        cout << "[1] Create a travel packing plan\n";
        cout << "[2] View and update packing checklists\n";
        cout << "[0] Go Back\nChoice: ";
        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid menu number.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 0) return;

        if (choice == 1) {
            string destination, travelDate, tripType, weather, activities;
            int days = 0;
            cout << "Destination: ";
            getline(cin, destination);
            cout << "Departure date (YYYY-MM-DD): ";
            getline(cin, travelDate);
            cout << "Number of days: ";
            if (!(cin >> days) || days < 1 || days > 90) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Please enter a trip length between 1 and 90 days.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Trip type (Vacation / Business / Adventure / Family visit): ";
            getline(cin, tripType);
            cout << "Expected weather (Hot / Rainy / Cold / Mixed): ";
            getline(cin, weather);
            cout << "Planned activities (e.g. beach, hiking, meetings): ";
            getline(cin, activities);
            destination = travelField(destination);
            travelDate = travelField(travelDate);
            tripType = travelField(tripType);
            weather = travelField(weather);
            activities = travelField(activities);
            if (destination.empty() || travelDate.empty() || tripType.empty() || weather.empty() || activities.empty()) {
                cout << "Destination, date, and trip type are required. Nothing was saved.\n";
                continue;
            }

            // How many of each thing, from the number of days.
            // Example: 2 days = 2 tops, 1 bottom, 1 pair of shoes.
            int topsQty = min(days, 5);
            int bottomsQty = min((days + 1) / 2, 4);
            bool needOuterwear = (containsIgnoreCase(tripType, "adventure") ||
                                  containsIgnoreCase(tripType, "business") ||
                                  containsIgnoreCase(weather, "cold") ||
                                  containsIgnoreCase(weather, "rainy") ||
                                  containsIgnoreCase(weather, "mixed"));
            bool isRainy = containsIgnoreCase(weather, "rainy");
            bool isHot = containsIgnoreCase(weather, "hot");
            bool isCold = containsIgnoreCase(weather, "cold");
            bool isBeach = containsIgnoreCase(activities, "beach") || containsIgnoreCase(activities, "swim");
            bool isHiking = containsIgnoreCase(activities, "hiking") || containsIgnoreCase(activities, "trek");
            bool isBusiness = containsIgnoreCase(tripType, "business") ||
                              containsIgnoreCase(activities, "meeting");

            // Pick clean / ready clothes from your own wardrobe first.
            // isAvailable means Clean/Ready; In Laundry items are not packed.
            vector<string> cleanTops, cleanBottoms, cleanShoes, cleanOuter;
            // Essential items you do not own yet, by category, for the
            // specific buy-it names below (instead of generic fallbacks).
            vector<ClothingItem> missing = missingEssentials();
            vector<string> missingTops, missingBottoms, missingShoes, missingOuter;
            for (const auto& e : missing) {
                if (e.category == "Upper") missingTops.push_back(e.name);
                else if (e.category == "Lower") missingBottoms.push_back(e.name);
                else if (e.category == "Footwear") missingShoes.push_back(e.name);
                else if (e.category == "Outerwear") missingOuter.push_back(e.name);
            }
            for (const auto& item : clothingCatalogue) {
                if (!item.isOwned || !item.isAvailable) continue;
                if (toLower(item.targetGroup) != toLower(user.targetGroup) &&
                    toLower(item.targetGroup) != "unisex") continue;
                if (item.category == "Upper") cleanTops.push_back(item.name);
                else if (item.category == "Lower") cleanBottoms.push_back(item.name);
                else if (item.category == "Footwear") cleanShoes.push_back(item.name);
                else if (item.category == "Outerwear") cleanOuter.push_back(item.name);
            }

            // Build the suggestion in plain groups, so the user can see
            // at once what clothes, what shoes, and what other things
            // to pack for this destination, weather, and number of days.
            vector<PackItem> clothes, shoes, outerwear, weatherItems, activityItems, essentials;
            for (int i = 0; i < topsQty; ++i) {
                if (i < static_cast<int>(cleanTops.size()))
                    clothes.push_back({cleanTops[static_cast<size_t>(i)], "Clothing", 1, "clean top from your wardrobe"});
                else {
                    size_t mi = static_cast<size_t>(i) - cleanTops.size();
                    string name = (mi < missingTops.size()) ? missingTops[mi] : "Suitable top (not in wardrobe)";
                    clothes.push_back({name, "Clothing", 1, "you do not own this - you can buy it"});
                }
            }
            for (int i = 0; i < bottomsQty; ++i) {
                if (i < static_cast<int>(cleanBottoms.size()))
                    clothes.push_back({cleanBottoms[static_cast<size_t>(i)], "Clothing", 1, "clean bottom from your wardrobe"});
                else {
                    size_t mi = static_cast<size_t>(i) - cleanBottoms.size();
                    string name = (mi < missingBottoms.size()) ? missingBottoms[mi] : "Suitable bottom (not in wardrobe)";
                    clothes.push_back({name, "Clothing", 1, "you do not own this - you can buy it"});
                }
            }
            if (!cleanShoes.empty())
                shoes.push_back({cleanShoes[0], "Footwear", 1, "comfortable shoes from your wardrobe"});
            else
                shoes.push_back({missingShoes.empty() ? "Comfortable shoes (not in wardrobe)" : missingShoes[0], "Footwear", 1, "you do not own this - you can buy it"});
            if (isBeach)
                shoes.push_back({"Sandals / beach footwear", "Footwear", 1, "for the beach"});
            if (isHiking)
                shoes.push_back({"Comfortable activity shoes", "Footwear", 1, "for hiking / trekking"});

            if (needOuterwear) {
                if (!cleanOuter.empty())
                    outerwear.push_back({cleanOuter[0], "Outerwear", 1, "weather-appropriate layer from your wardrobe"});
                else
                    outerwear.push_back({missingOuter.empty() ? "Weather-appropriate outer layer" : missingOuter[0], "Outerwear", 1, "you do not own this - you can buy it"});
            }
            if (isRainy) weatherItems.push_back({"Compact umbrella or raincoat", "Weather essential", 1, "rainy weather"});
            if (isHot) weatherItems.push_back({"Sunscreen and sun protection", "Weather essential", 1, "hot weather"});
            if (isCold) weatherItems.push_back({"Warm layer / jacket", "Weather essential", 1, "cold weather"});

            if (isBeach) activityItems.push_back({"Swimwear and beachwear", "Activity item", 1, "beach / swimming"});
            if (isHiking) activityItems.push_back({"Hiking essentials (water bottle, cap)", "Activity item", 1, "hiking / trekking"});
            if (isBusiness) activityItems.push_back({"Formal shirt and meeting outfit", "Activity item", 1, "business / meetings"});

            essentials.push_back({"Underwear", "Essentials", days, "one per day"});
            essentials.push_back({"Socks", "Essentials", days, "one pair per day"});
            essentials.push_back({"Toiletries", "Essentials", 1, "toothbrush, soap, etc."});
            essentials.push_back({"Phone charger", "Essentials", 1, "keep your phone charged"});
            essentials.push_back({"ID and travel documents", "Essentials", 1, "ticket, ID, money"});

            // Show the suggestion right now, before saving it.
            cout << "\n---------------- PACKING SUGGESTION ----------------\n";
            cout << destination << " | " << travelDate << " | " << days
                 << " day(s) | " << tripType << " | Weather: " << weather << "\n";
            cout << "For " << days << " day(s), pack:\n";
            cout << "\n  Clothes to pack (" << clothes.size() << "):\n";
            for (const auto& p : clothes)
                cout << "    - " << p.name << " x" << p.qty << " (" << p.why << ")\n";
            cout << "\n  Shoes to pack:\n";
            for (const auto& p : shoes)
                cout << "    - " << p.name << " x" << p.qty << " (" << p.why << ")\n";
            if (!outerwear.empty()) {
                cout << "\n  Outerwear / weather layer:\n";
                for (const auto& p : outerwear)
                    cout << "    - " << p.name << " x" << p.qty << " (" << p.why << ")\n";
            } else {
                cout << "\n  Outerwear: no outer layer needed for this weather.\n";
            }
            if (!weatherItems.empty()) {
                cout << "\n  Weather essentials:\n";
                for (const auto& p : weatherItems)
                    cout << "    - " << p.name << " x" << p.qty << " (" << p.why << ")\n";
            }
            if (!activityItems.empty()) {
                cout << "\n  For your activities (" << activities << "):\n";
                for (const auto& p : activityItems)
                    cout << "    - " << p.name << " x" << p.qty << " (" << p.why << ")\n";
            }
            cout << "\n  Other things to pack:\n";
            for (const auto& p : essentials)
                cout << "    - " << p.name << " x" << p.qty << " (" << p.why << ")\n";
            cout << "\nQuantities are starter estimates; adjust them for laundry access.\n";

            // Save the same suggestion, so menu [2] can show and tick it.
            const string tripId = to_string(static_cast<long long>(time(nullptr)));
            ofstream out(fileName, ios::app);
            if (!out) {
                cout << "Could not open " << fileName << " for writing.\n";
                continue;
            }
            out << "T|" << tripId << "|" << destination << "|" << travelDate << "|"
                << days << "|" << tripType << "|" << weather << "|" << activities << "\n";
            auto saveItems = [&](const vector<PackItem>& items) {
                for (const auto& p : items)
                    out << "P|" << tripId << "|" << travelField(p.name) << "|"
                        << p.kind << "|" << p.qty << "|0\n";
            };
            saveItems(clothes);
            saveItems(shoes);
            saveItems(outerwear);
            saveItems(weatherItems);
            saveItems(activityItems);
            saveItems(essentials);
            out.close();
            cout << "\n[SAVED] Packing plan created for " << destination << ".\n";
            cout << "You can view it and tick items off in [2] View and update packing checklists.\n";
            cout << "\nPress Enter to continue...";
            cin.get();
        } else if (choice == 2) {
            ifstream in(fileName);
            vector<string> lines;
            string line;
            vector<vector<string>> trips;
            while (getline(in, line)) {
                lines.push_back(line);
                auto fields = split(line, '|');
                if (fields.size() >= 8 && fields[0] == "T") trips.push_back(fields);
            }
            if (trips.empty()) {
                cout << "No travel plans yet. Create one first.\n";
                continue;
            }
            cout << "\nYOUR TRIPS\n";
            for (size_t i = 0; i < trips.size(); ++i)
                cout << "[" << i + 1 << "] " << trips[i][2] << " | " << trips[i][3]
                     << " | " << trips[i][4] << " day(s) | " << trips[i][5] << " | " << trips[i][6] << "\n";
            cout << "Select a trip number (0 to cancel): ";
            size_t selected;
            if (!(cin >> selected) || selected > trips.size()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid trip selection.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (selected == 0) continue;
            const string tripId = trips[selected - 1][1];
            vector<size_t> itemLineIndexes;
            cout << "\nPACKING CHECKLIST — " << trips[selected - 1][2] << "\n";
            cout << "Weather: " << trips[selected - 1][6] << " | Activities: " << trips[selected - 1][7] << "\n";
            for (size_t i = 0; i < lines.size(); ++i) {
                auto fields = split(lines[i], '|');
                if (fields.size() >= 6 && fields[0] == "P" && fields[1] == tripId) {
                    itemLineIndexes.push_back(i);
                    cout << "[" << itemLineIndexes.size() << "] "
                         << (fields[5] == "1" ? "[PACKED] " : "[ ] ")
                         << fields[2] << " — " << fields[3] << " — Qty: " << fields[4] << "\n";
                }
            }
            if (itemLineIndexes.empty()) {
                cout << "No checklist items found for this trip.\n";
                continue;
            }
            cout << "Enter item number to toggle packed status (0 to return): ";
            size_t itemChoice;
            if (!(cin >> itemChoice) || itemChoice > itemLineIndexes.size()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid item number.\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (itemChoice == 0) continue;
            size_t lineIndex = itemLineIndexes[itemChoice - 1];
            auto fields = split(lines[lineIndex], '|');
            fields[5] = fields[5] == "1" ? "0" : "1";
            lines[lineIndex] = "P|" + fields[1] + "|" + fields[2] + "|" + fields[3] + "|" + fields[4] + "|" + fields[5];
            ofstream out(fileName);
            for (const auto& savedLine : lines) out << savedLine << "\n";
            cout << "[UPDATED] Packing status saved.\n";
        } else {
            cout << "Invalid choice. Please choose 0, 1, or 2.\n";
        }
    }
}
