#include <bits/stdc++.h>
#include <fstream>
#include <chrono> // For measuring time
using namespace std;
using namespace chrono;

void generate(char* arr, int i, string s, int len, ofstream& outFile) {
	if (i == 0) {
	    if (outFile.is_open()) {
	        outFile << s << "\n"; // Write the password to the file
	    }
	    return;
	}

	for (int j = 0; j < len; j++) {
	    string appended = s + arr[j];
	    cout << appended << "\n";
	    generate(arr, i - 1, appended, len, outFile);
	}
}

void crack(char* arr, int len, int pas_len) {
	ofstream outFile("/home/kali/Desktop/pass_crack/passwords.txt", ios::app); // Open the file in append mode

	if (!outFile.is_open()) {
	    cerr << "Error opening file!" << endl;
	    return;
	}

	// Generate passwords only of length 3
	generate(arr, pas_len, "", len, outFile);

	outFile.close(); // Close the file
}

int main(int argc, char *argv[]) {
	char arr[] = {
                '!', '"', '#', '$', '%', '&', '\'', '(', ')', '*', '+', ',', '-', '.', '/', 
                '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', ':', ';', '<', '=', '>', '?', 
                '@', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 
                'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', '[', '\\', ']', '^', '_', 
                '`', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 
                'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z', '{', '|', '}', '~', ' '
            };
	int len = sizeof(arr) / sizeof(arr[0]); // Total number of characters in the array
	int pas_len = stoi(argv[1]);
	// Measure the time taken
	auto start = high_resolution_clock::now();
	crack(arr, len, pas_len);
	auto end = high_resolution_clock::now();

	auto duration = duration_cast<milliseconds>(end - start);
	cout << "Time taken: " << duration.count() << " milliseconds" << endl;

	return 0;
}
