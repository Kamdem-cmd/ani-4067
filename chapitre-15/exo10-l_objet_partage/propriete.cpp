#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Message {
    long long arrivee;
    long long id;
    std::string action;
    int ordre;
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int N = 0;
    if (!(std::cin >> N)) return 0;

    std::vector<Message> msgs(N);
    for (int i = 0; i < N; ++i) {
        long long t = 0, id = 0, lat = 0;
        std::string action;
        std::cin >> t >> id >> action >> lat;
        msgs[i] = {t + lat, id, action, i};
    }

    std::stable_sort(msgs.begin(), msgs.end(), [](const Message& a, const Message& b) {
        return a.arrivee < b.arrivee;
    });

    long long proprietaire = 0;
    long long accordes = 0;
    long long refuses = 0;
    long long ignores = 0;

    for (const auto& m : msgs) {
        std::string res;
        if (m.action == "PRENDRE") {
            if (proprietaire == 0) {
                proprietaire = m.id;
                accordes++;
                res = "ACCORDE";
            } else {
                refuses++;
                res = "REFUSE";
            }
        } else if (m.action == "LACHER") {
            if (proprietaire == m.id) {
                proprietaire = 0;
                res = "RENDU";
            } else {
                ignores++;
                res = "IGNORE";
            }
        }
        std::cout << m.arrivee << " " << m.id << " " << m.action << " " << res << "\n";
    }

    std::cout << "ACCORDES " << accordes
              << " REFUSES " << refuses
              << " IGNORES " << ignores << "\n";
    std::cout << "PROPRIETAIRE " << proprietaire << "\n";
    return 0;
}