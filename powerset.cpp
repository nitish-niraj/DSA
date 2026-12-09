//print the divisors of a number 15

#include<iostream>
using namespace std;

void printDivisors(int n) {
    cout << "Divisors of " << n << " are: ";
    int sum = 0;
    for (int i = 1; i <= n; i++) {
        if (n % i == 0) {
            cout << i << " "<<endl;
            sum += i;
        }
    }
    cout << "Sum of divisors: " << sum << endl;
}

int main() {
    printDivisors(15);
    return 0;
}