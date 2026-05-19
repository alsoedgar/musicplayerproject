#include "filehandler.h"
#include "songs.h"
#include "songnodes.h"
#include <iostream>
#include <fstream>
#include <sstream>

using std::cout;
using std::endl;
using std::string;

void savePlaylistToFile(string filename, Playlist& playlist) {
    std::ofstream outFile(filename);
    if (!outFile) {
        cout << "Error: Could not open file \"" << filename << "\" for writing!\n";
        return;
    }

    // Traverse the linked list starting from the head node
    songNodes* temp = playlist.getHead();
    while (temp != nullptr) {
        // Stream the song attributes to disk using a pipe delimiter
        outFile << temp->mySong.getSongName() << "|"
                << temp->mySong.getArtist() << "|"
                << temp->mySong.getDuration() << "\n";
        temp = temp->next;
    }

    outFile.close();
    cout << "Playlist safely saved to \"" << filename << "\" successfully!\n";
}

void loadPlaylistFromFile(string filename, Playlist& playlist) {
    std::ifstream inFile(filename);
    if (!inFile) {
        cout << "Notice: No file named \"" << filename << "\" found. Starting with an empty playlist.\n";
        return;
    }

    string line;
    int songsLoaded = 0;

    // Read the text file line by line
    while (std::getline(inFile, line)) {
        // Skip empty lines if they exist
        if (line.empty()) continue;

        std::stringstream ss(line);
        string title, artist, durationStr;

        // Extract substrings split by the '|' pipe character
        if (std::getline(ss, title, '|') &&
            std::getline(ss, artist, '|') &&
            std::getline(ss, durationStr, '|')) {
            
            try {
                // Convert the extracted duration string back into an integer
                int duration = std::stoi(durationStr);
                
                // Construct the song and append it to our custom linked list
                playlist.addSong(Song(title, artist, duration));
                songsLoaded++;
            } catch (...) {
                cout << "Warning: Skipping corrupted log line in data file.\n";
            }
        }
    }

    inFile.close();
    if (songsLoaded > 0) {
        cout << "Loaded " << songsLoaded << " songs from \"" << filename << "\" into memory!\n";
    }
}