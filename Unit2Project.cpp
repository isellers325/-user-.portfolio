#include <iostream>
#include <vector>
#include <string>

int ternarySearch(const std::vector<std::string>& playlist, const std::string& song) {
    int left = 0;
    int right = playlist.size() - 1;

    while (left <= right) {
        // Split into three parts
        int mid1 = left + (right - left) / 3;
        int mid2 = right - (right - left) / 3;

        // Check midpoints
        if (playlist[mid1] == song) {
            return mid1;
        }
        if (playlist[mid2] == song) {
            return mid2;
        }

        // Determine which of the 3 zones to search
        if (song < playlist[mid1]) {
            // Search in first third
            right = mid1 - 1;
        }
        else if (song > playlist[mid2]) {
            // Search in third third
            left = mid2 + 1;
        }
        else {
            // Search in middle third
            left = mid1 + 1;
            right = mid2 - 1;
        }
    }

    return -1; // Not found
}

int main() {
    std::vector<std::string> playlist = {
        "Blitz", "Cold Love", "Fabricated", "Menace", "Bad Morning", "Survive"
    };

    std::string songToFind = "Bad Morning";

    int index = ternarySearch(playlist, songToFind);

    if (index != -1) {
        std::cout << "Song found at index: " << index << std::endl;
    }
    else {
        std::cout << "Song not found." << std::endl;
    }

    return 0;
}
 

