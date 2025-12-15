#include <iostream>
#include <vector>
#include <algorithm>
#include <climits> // For INT_MAX

using namespace std;

// Structure to store file information: its original index and size
struct File {
    int index; // Original file index
    int size;  // File size in MB
};

// Comparator to sort files in descending order of size
bool compareFiles(const File& a, const File& b) {
    return a.size > b.size; // Larger files come first
}

// Function to assign files to disks using a greedy best-fit decreasing strategy
vector<int> AssignFilesToDisks(int n, const vector<int>& sizes, int m, vector<int>& diskCapacities) {
    // Step 1: Prepare a list of files with their indices
    vector<File> files(n);
    for (int i = 0; i < n; ++i) {
        files[i].index = i;    // Original file index
        files[i].size = sizes[i]; // File size
    }

    // Step 2: Sort files from largest to smallest
    sort(files.begin(), files.end(), compareFiles);

    // Step 3: Initialize the mapping array
    // map[i] = disk index assigned to file i (-1 means unassigned)
    vector<int> map(n, -1);

    // Step 4: Assign each file to the "best-fit" disk
    for (const auto& file : files) {
        int bestDisk = -1;        // Disk index with the least leftover space
        int minRemaining = INT_MAX; // Minimum leftover space after placing the file

        // Step 4a: Check all disks to find the best fit
        for (int d = 0; d < m; ++d) {
            // Only consider disks that can accommodate the file
            if (diskCapacities[d] >= file.size) {
                int leftover = diskCapacities[d] - file.size; // Remaining space if file is placed

                // Choose the disk that leaves the least leftover space
                if (leftover < minRemaining) {
                    minRemaining = leftover;
                    bestDisk = d;
                }
            }
        }

        // Step 4b: Assign the file if a suitable disk was found
        if (bestDisk != -1) {
            map[file.index] = bestDisk;               // Record the disk assignment
            diskCapacities[bestDisk] -= file.size;   // Update the remaining capacity
        }
        else {
            // Optional: print a warning if the file does not fit on any disk
            cerr << "Warning: File " << file.index << " does not fit on any disk.\n";
        }
    }

    // Step 5: Return the file-to-disk mapping
    return map;
}

int main() {
    // Example: 5 files and 3 disks
    int n = 5;
    vector<int> sizes = { 70, 50, 30, 60, 40 };     // File sizes in MB
    int m = 3;
    vector<int> diskCapacities = { 100, 100, 100 }; // Disk capacities in MB

    // Call the assignment function
    vector<int> map = AssignFilesToDisks(n, sizes, m, diskCapacities);

    // Output the assignment results
    cout << "File assignments (file_index : disk_index):\n";
    for (int i = 0; i < n; ++i) {
        if (map[i] != -1)
            cout << "File " << i << " -> Disk " << map[i] << "\n";
        else
            cout << "File " << i << " -> Not assigned\n";
    }

    return 0;
}
