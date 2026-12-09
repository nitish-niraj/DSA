// ============================================================
//  BOYER-MOORE STRING MATCHING ALGORITHM  (simple version)
//  File : boyer.cpp
// ============================================================
//
//  WHAT IS THE PROBLEM?
//  --------------------
//  We have a big string called TEXT and a small string called PATTERN.
//  We want to find every index of the text where the pattern appears.
//
//  HOW DOES BOYER-MOORE WORK?  (one paragraph, easy to explain)
//  -----------------------------------------------------------
//  The normal (naive) method compares LEFT to RIGHT and shifts the pattern
//  by only 1 position at a time.  Boyer-Moore compares the pattern
//  RIGHT to LEFT.  The moment one character does not match, this alignment
//  cannot be a match, so we may slide the pattern to the right by MORE than
//  one position.  Two rules ("heuristics") tell us how far we may slide:
//
//   RULE 1 - BAD CHARACTER RULE
//       The character of the text where the comparison failed is the
//       "bad character".  We slide the pattern so that this bad character
//       lines up with its LAST occurrence inside the pattern.  If the bad
//       character is not in the pattern at all, the pattern can jump over
//       that character completely.
//
//   RULE 2 - GOOD SUFFIX RULE
//       The part of the pattern that DID match before the failure is the
//       "good suffix".  If the same suffix appears again earlier inside the
//       pattern, we can slide the pattern so that the suffix lines up there.
//
//   We try both rules and take the LARGER shift (that is safe and fastest).
//
//  WHY IS IT FAST?
//  ---------------
//   Best case    : O(n / m)   -> very fast, roughly one comparison per m chars
//   Worst case   : O(n * m)   -> same as naive, never worse
//   Preprocessing: two small tables, built only from the pattern.
//
//  (In this teaching version we build the good-suffix table with a short
//   simple loop.  The textbook `ADACA3.cpp` in this folder builds the same
//   table faster using a "border" array.)
//
// ============================================================

#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int ALPHABET = 256;   // every possible character (ASCII) has an entry

// ------------------------------------------------------------
//  PRINTING HELPERS  (used only to show the steps nicely)
// ------------------------------------------------------------

// Show one alignment: the text line, and the pattern placed below it.
void printAlignment(const string &text, const string &pattern, int start)
{
	cout << "   text    : " << text << "\n";
	cout << "   pattern : ";
	for (int k = 0; k < start; k++) cout << ' ';          // spaces = offset
	for (int k = 0; k < (int)pattern.size(); k++) cout << pattern[k];
	cout << "\n";
}

// ------------------------------------------------------------
//  TABLE 1 : BAD CHARACTER TABLE
// ------------------------------------------------------------
// last[c] = the index of the LAST occurrence of character c in the pattern,
//           or -1 if that character is not in the pattern at all.
//
// Example with pattern = "EXAMPLE":
//   last['E'] = 6   (E appears at 0, 2 and 6 -> we keep the last one)
//   last['X'] = 1
//   last['Z'] = -1  (Z is not in the pattern)
vector<int> buildBadCharTable(const string &pattern)
{
	vector<int> last(ALPHABET, -1);      // -1 means "not in the pattern"

	for (int i = 0; i < (int)pattern.size(); i++)
	{
		// (unsigned char) keeps the index safe for non-English characters
		last[(unsigned char)pattern[i]] = i;
	}
	return last;
}

// ------------------------------------------------------------
//  TABLE 2 : GOOD SUFFIX TABLE
// ------------------------------------------------------------
// goodShift[L] = how far we may slide the pattern when the LAST L characters
//                of the pattern matched and the comparison failed at the
//                position just before them.
//
// How we fill it (simple idea):
//   If we slide the pattern right by s positions, then the character that
//   was at pattern position k arrives where pattern position (k - s) was.
//   The slide is SAFE only if every overlapping pair of characters agrees,
//   i.e. pattern[k - s] == pattern[k].  We take the smallest safe s >= 1.
vector<int> buildGoodSuffixTable(const string &pattern)
{
	int m = (int)pattern.size();
	vector<int> goodShift(m + 1, m);     // m = "slide the whole pattern" (worst case)

	for (int L = 0; L <= m; L++)                 // L = length of matched suffix
	{
		for (int s = 1; s <= m; s++)             // try small slides first
		{
			bool safe = true;

			for (int k = m - L; k < m; k++)      // k walks over the matched suffix
			{
				int before = k - s;              // where this char used to be
				if (before >= 0 && pattern[before] != pattern[k])
				{
					safe = false;                // characters would disagree
					break;
				}
			}

			if (safe)
			{
				goodShift[L] = s;                // first safe slide is the best one
				break;                           // (s = m is always safe, so we always find one)
			}
		}
	}
	return goodShift;
}

// ------------------------------------------------------------
//  THE MAIN ALGORITHM
// ------------------------------------------------------------
// Returns every starting index of the text where the pattern occurs.
// showSteps = true  -> prints the search step by step (good for teaching)
vector<int> boyerMoore(const string &text, const string &pattern, bool showSteps)
{
	vector<int> positions;                       // all answers are collected here
	int n = (int)text.size();
	int m = (int)pattern.size();

	// Small but important special cases
	if (m == 0) return positions;                 // empty pattern -> nothing to do
	if (m > n) return positions;                  // pattern bigger than text -> no match

	vector<int> last = buildBadCharTable(pattern);       // Rule 1 data
	vector<int> goodShift = buildGoodSuffixTable(pattern); // Rule 2 data

	int start = 0;          // start = index of the text where pattern[0] is placed
	int alignments = 0;     // how many times we placed the pattern
	int comparisons = 0;    // how many characters we compared

	while (start <= n - m)              // while the pattern still fits inside the text
	{
		alignments++;
		int i = m - 1;                  // we compare from RIGHT ... i = last index of pattern

		if (showSteps)
		{
			cout << "\nStep " << alignments << " : pattern placed at index "
			     << start << "\n";
			printAlignment(text, pattern, start);
		}

		// ---- compare the pattern with the text, from RIGHT to LEFT ----
		while (i >= 0)
		{
			comparisons++;
			if (pattern[i] == text[start + i])
			{
				if (showSteps) cout << "   matched    : pattern[" << i
				                    << "] = '" << pattern[i] << "'\n";
				i--;                    // good, check the character to the left
			}
			else
			{
				if (showSteps) cout << "   mismatched : pattern[" << i
				                    << "] = '" << pattern[i] << "'  but  text["
				                    << (start + i) << "] = '" << text[start + i] << "'\n";
				break;                  // stop this alignment, we must slide
			}
		}

		if (i < 0)
		{
			// ---------------------------------------------------
			//  i became -1  =>  every character matched  =>  MATCH
			// ---------------------------------------------------
			positions.push_back(start);
			if (showSteps) cout << "   >>> MATCH found at index " << start << "\n";

			// keep searching for more matches: use the good-suffix slide for L = m
			start = start + goodShift[m];
		}
		else
		{
			// ---------------------------------------------------
			//  MISMATCH at pattern index i  ->  slide the pattern
			// ---------------------------------------------------
			char badCharacter = text[start + i];

			// RULE 1 : bad character shift
			int badCharShift = i - last[(unsigned char)badCharacter];

			// RULE 2 : good suffix shift (m - 1 - i characters already matched)
			int L = m - 1 - i;
			int goodSuffixShift = goodShift[L];

			// Slide by the bigger of the two.  Never slide by 0 or a negative
			// number, otherwise the loop would never end.
			int move = max(badCharShift, goodSuffixShift);
			if (move < 1) move = 1;

			if (showSteps) cout << "   bad character shift = " << badCharShift
			                    << " , good suffix shift = " << goodSuffixShift
			                    << "  =>  slide by " << move << "\n";

			start = start + move;
		}
	}

	if (showSteps)
	{
		cout << "\nTotal placements of the pattern : " << alignments << "\n";
		cout << "Total character comparisons      : " << comparisons << "\n";
	}

	return positions;
}

// ------------------------------------------------------------
//  NAIVE (SLOW) METHOD - only used to check our answer
// ------------------------------------------------------------
// It compares left to right and moves 1 step at a time.
vector<int> naiveSearch(const string &text, const string &pattern)
{
	vector<int> positions;
	int n = (int)text.size(), m = (int)pattern.size();
	if (m == 0 || m > n) return positions;

	for (int start = 0; start <= n - m; start++)
	{
		int i = 0;
		while (i < m && text[start + i] == pattern[i]) i++;
		if (i == m) positions.push_back(start);   // whole pattern matched
	}
	return positions;
}

// ------------------------------------------------------------
//  MAIN PROGRAM
// ------------------------------------------------------------
int main()
{
	// Default example (the classic one used in textbooks)
	string text = "HERE IS A SIMPLE EXAMPLE";
	string pattern = "EXAMPLE";

	cout << "Enter the text    (press Enter to use the default) : ";
	getline(cin, text);
	if (text.empty()) text = "HERE IS A SIMPLE EXAMPLE";

	cout << "Enter the pattern (press Enter to use the default) : ";
	getline(cin, pattern);
	if (pattern.empty()) pattern = "EXAMPLE";

	cout << "\n==============================" << endl;
	cout << " Text    : " << text << endl;
	cout << " Pattern : " << pattern << endl;
	cout << "==============================\n" << endl;

	// Run Boyer-Moore, printing every step
	vector<int> answer = boyerMoore(text, pattern, true);

	// Print the final answer
	cout << "\nPattern found at index/indices : ";
	if (answer.empty())
	{
		cout << "NOT FOUND";
	}
	else
	{
		for (int k = 0; k < (int)answer.size(); k++)
		{
			if (k > 0) cout << ", ";
			cout << answer[k];
		}
	}
	cout << endl;

	// Check the answer with the simple naive method
	vector<int> check = naiveSearch(text, pattern);
	cout << "Same as the naive method?      : "
	     << (answer == check ? "YES" : "NO (something is wrong!)") << endl;

	return 0;
}
