#include <bits/stdc++.h>
using namespace std;

struct Item {
    int weight, value;
};

bool cmp(Item a, Item b) {
    return (double)a.value / a.weight >
           (double)b.value / b.weight;
}

int main() {
    int n, W;
    cin >> n >> W;

    vector<Item> items(n);

    for (int i = 0; i < n; i++)
        cin >> items[i].weight >> items[i].value; 

    sort(items.begin(), items.end(), cmp);

    double ans = 0;

    for (auto item : items) {
        if (W >= item.weight) {
            W -= item.weight;
            ans += item.value;
        } 
        else {
            ans += (double)item.value * W / item.weight;
            break;
        }
    }

    cout << "Maximum value = " << ans << endl;

    return 0;
}