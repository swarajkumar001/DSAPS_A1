#include <iostream>
#include <map>
#include <vector>
using namespace std;



int main() {
    int tastecase; 
    cin >> tastecase; // enter the number of tastecase you want to check.....

    map<long long, long long> skyline;  // key: x-coordinate, value: height
    skyline[0] = 0;  // ground level at position initialize it with ...0

    while (tastecase--) {
        int querysign; 
        cin >> querysign;

        if (querysign == 0) {
            long long left, right, height;
            cin >> left >> right >> height;

            // Insert right part if absent...........
            auto Itr = skyline.lower_bound(right);
            if (Itr == skyline.end() || Itr->first != right) {
                // if Itr is .begin()......
                long long prevValue = 0;
                if (Itr != skyline.begin()) {
                    prevValue = prev(Itr)->second;
                }
                skyline[right] = prevValue;
            }


            // Insert left part if absent.....
            auto Itl = skyline.lower_bound(left);
            if (Itl == skyline.end() || Itl->first != left) {
                long long prevValue = 0;
                if (Itl != skyline.begin()) {
                    prevValue = prev(Itl)->second;
                }
                skyline[left] = prevValue;
            }


            // Update heights between left part   and right part ..........
            Itl = skyline.find(left);
            auto endIt = skyline.find(right);

            vector<long long> update;
            for (auto it = Itl; it != endIt; ++it) {
                if (it->second < height) {
                    update.push_back(it->first);
                }
            }

            for (long long key : update) {
                skyline[key] = height;
            }


        } 
        
        
        else {
            // print the points where height changes......
            long long prevheight = -1;
            for (auto &point : skyline) {
                if (point.second != prevheight) {
                    cout << point.first << " " << point.second << "\n";
                    prevheight = point.second;
                }

            }

        }
        
    }

    
    return 0;
}




