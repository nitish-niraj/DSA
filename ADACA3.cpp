//write the code for the boyer-moore algorithm in C++17

#include<bits/stdc++.h>
using namespace std;

vector<int> boyerMoore(const string& text, const string& pattern) {
	vector<int> matches;
	int n = static_cast<int>(text.size());
	int m = static_cast<int>(pattern.size());

	if (m == 0) {
		for (int i = 0; i <= n; ++i) matches.push_back(i);
		return matches;
	}
	if (m > n) return matches;

	vector<int> last(256, -1);
	for (int i = 0; i < m; ++i)
		last[static_cast<unsigned char>(pattern[i])] = i;

	vector<int> shift(m + 1, 0), border(m + 1, 0);
	int i = m, j = m + 1;
	border[i] = j;
	while (i > 0) {
		while (j <= m && pattern[i - 1] != pattern[j - 1]) {
			if (shift[j] == 0) shift[j] = j - i;
			j = border[j];
		}
		--i;
		--j;
		border[i] = j;
	}

	j = border[0];
	for (i = 0; i <= m; ++i) {
		if (shift[i] == 0) shift[i] = j;
		if (i == j) j = border[j];
	}

	int offset = 0;
	while (offset <= n - m) {
		int k = m - 1;
		while (k >= 0 && pattern[k] == text[offset + k]) --k;
		if (k < 0) {
			matches.push_back(offset);
			offset += shift[0];
		} else {
			int badCharacterShift =
				k - last[static_cast<unsigned char>(text[offset + k])];
			offset += max(shift[k + 1], badCharacterShift);
		}
	}
	return matches;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	// Example text and pattern: no keyboard input is needed.
	string text = "ABAAABCD";
	string pattern = "ABC";

	vector<int> matches = boyerMoore(text, pattern);
	if (matches.empty()) {
		cout << "Pattern not found.\n";
	} else {
		cout << "Pattern found at index: ";
		for (size_t i = 0; i < matches.size(); ++i) {
			if (i > 0) cout << ", ";
			cout << matches[i];
		}
		cout << '\n';
	}
	return 0;
}