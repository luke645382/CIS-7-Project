#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Region {
    string language, firstCountry, secondCountry;
};
const vector<Region> regions = {
    {"Spanish", "Peru", "Colombia"}, {"French", "Senegal", "Cameroon"},
    {"English", "Kenya", "Ghana"}, {"Portuguese", "Brazil", "Mozambique"},
    {"Arabic", "Jordan", "Egypt"}
};
const vector<string> specialties = {
    "Pediatrics", "Surgery", "Cardiology", "Neurology", "Family Medicine"
};

struct Volunteer {  
    int id, region, specialty;
    string preference;
};

vector<Volunteer> makeRoster() {
    vector<Volunteer> roster;
    for (int r = 0; r < int(regions.size()); ++r) {
        for (int s = 0; s < int(specialties.size()); ++s) {
            // vary how many of the four prefer the first site (1, 2 or 3).
            int firstChoices = 1 + (r + s) % 3;
            for (int k = 0; k < 4; ++k) {
                string choice = k < firstChoices ? regions[r].firstCountry
                                                : regions[r].secondCountry;
                roster.push_back({int(roster.size()) + 1, r, s, choice});
            }
        }
    }
    return roster;
}

bool compatible(const Volunteer& a, const Volunteer& b) {
    return a.region == b.region && a.specialty == b.specialty;
}

void showOdds(const vector<Volunteer>& roster) {
    int possible = 0, matches = 0;
    // j starts after i so each unordered pair is counted once.
    for (size_t i = 0; i < roster.size(); ++i) {
        for (size_t j = i + 1; j < roster.size(); ++j) {
            ++possible;
            if (compatible(roster[i], roster[j])) ++matches;
        }
    }
    cout << fixed << setprecision(2)
         << "Random pair match probability (language and specialty): "
         << matches << "/" << possible << " = "
         << (possible ? 100.0 * matches / possible : 0.0) << "%\n";
}

void assignPairs(const vector<Volunteer>& roster) {
    vector<bool> used(roster.size(), false);
    int pairs = 0, preferred = 0;
    for (size_t i = 0; i < roster.size(); ++i) {
        if (used[i]) continue;
        const auto& a = roster[i];
        size_t partner = roster.size();
        for (size_t j = i + 1; j < roster.size(); ++j) {
            if (used[j] || !compatible(a, roster[j])) continue;
            if (partner == roster.size()) partner = j;
            if (a.preference == roster[j].preference) {
                partner = j;
                break;
            }
        }
        if (partner == roster.size()) {
            cout << "Unmatched ID " << a.id << '\n';
            continue;
        }
        const auto& b = roster[partner];
        used[i] = used[partner] = true;
        ++pairs;
        // the earlier ID breaks a tie between two eligible destinations
        string country = a.preference;
        preferred += 1 + (b.preference == country);
        cout << "IDs " << a.id << " + " << b.id << " | "
             << regions[a.region].language << " | " << specialties[a.specialty]
             << " | " << country;
        if (country != b.preference) cout << " (ID " << b.id << " preferred " << b.preference << ")";
        cout << '\n';
    }
    cout << pairs << " pairs, " << 2 * pairs << "/" << roster.size()
         << " assigned, " << preferred << " received their first choice.\n";
}

int main() {
    const auto roster = makeRoster();
    cout << "UCR Medical Center Volunteers | 60-day placements\n";
    showOdds(roster);
    string choice;
    while (true) {
        cout << "1. Show pairs   2. Show roster   0. Exit\nChoice: ";
        if (!getline(cin, choice) || choice == "0") break;
        cout << '\n';
        if (choice == "1") assignPairs(roster);
        else if (choice == "2") {
            for (const auto& v : roster)
                cout << "ID " << v.id << " | " << regions[v.region].language
                     << " | " << specialties[v.specialty] << " | prefers " << v.preference << '\n';
        } else cout << "Please enter 1, 2 or 0.\n";
    }
}
