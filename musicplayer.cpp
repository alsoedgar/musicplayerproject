#include "songs.h"
#include "playlist.h"
#include "playbackmanager.h"
#include "filehandler.h"
#include <iostream>
#include <string>
#include <vector>
#include <fstream> // Required for checking file existence in Case 17
#include <cstdio>  // Required for std::rename in Case 17

using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::vector;

struct PlaylistPair {
    string playlistName;
    Playlist playlistData;
};

void displayMenu(string activeName) {
    cout << "\n====================================\n";
    cout << "  MUSIC PLAYER (Active: " << activeName << ")\n";
    cout << "====================================\n";
    cout << "1. Add Song to Current Playlist\n";
    cout << "2. Remove Song from Current Playlist\n";
    cout << "3. Play Current Song\n";
    cout << "4. Next Song\n";
    cout << "5. Play Previous Track (Structural)\n";
    cout << "6. Backtrack (Listening History Stack)\n";
    cout << "7. Search for a Song\n";
    cout << "8. View Current Playlist Tracks\n";
    cout << "9. View Up-Next Queue\n";
    cout << "10. View Recently Played History\n";
    cout << "------------------------------------\n";
    cout << "11. Create a New Named Playlist\n";
    cout << "12. Copy Current Playlist to a New Name\n";
    cout << "13. Switch Playlist by Name\n";
    cout << "14. List All Available Playlists\n";
    cout << "------------------------------------\n";
    cout << "15. Save Current Playlist to Text File\n";
    cout << "16. Load Playlist from Text File\n";
    cout << "17. Rename Current Playlist & Text File\n"; // <-- Updated Label
    cout << "0. Exit\n";
    cout << "====================================\n";
    cout << "Enter your choice: ";
}

int main() {
    vector<PlaylistPair> library;
    PlaybackManager player;
    
    PlaylistPair initialPair;
    initialPair.playlistName = "Favorites";
    initialPair.playlistData = Playlist();
    
    library.push_back(initialPair);
    int activeIndex = 0;

    player.loadPlaylist(library[activeIndex].playlistData);
    cout << "System initialized successfully. Welcome!" << endl;

    int choice = -1;
    string title, artist, nameInput, filenameInput;
    int duration;

    while (choice != 0) {
        displayMenu(library[activeIndex].playlistName);
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            string garbage;
            cin >> garbage;
            continue;
        }

        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter song name: ";
                getline(cin, title);
                cout << "Enter artist: ";
                getline(cin, artist);
                cout << "Enter duration (seconds): ";
                cin >> duration;
                cin.ignore();
                
                library[activeIndex].playlistData.addSong(Song(title, artist, duration));
                cout << "Song added to \"" << library[activeIndex].playlistName << "\" successfully!\n";
                break;
                
            case 2:
                cout << "Enter song title to remove: ";
                getline(cin, title);
                library[activeIndex].playlistData.removeSong(title);
                break;
                
            case 3:
                player.play();
                break;
                
            case 4:
                player.nextSong();
                break;
                
            case 5:
                player.prevSong();
                break;
                
            case 6:
                player.goToPrevSong();
                break;
                
            case 7:
                cout << "Enter song title to search: ";
                getline(cin, title);
                if (library[activeIndex].playlistData.searchSong(title)) {
                    cout << "Yes! The song is in the playlist.\n";
                } else {
                    cout << "No, that song is not in the playlist.\n";
                }
                break;
                
            case 8:
                library[activeIndex].playlistData.displayAll();
                break;
                
            case 9:
                player.displayQueue();
                break;
                
            case 10:
                player.displayHistory();
                break;
                
            case 11: {
                cout << "Enter a unique name for your new playlist: ";
                getline(cin, nameInput);
                
                bool nameExists = false;
                for (size_t i = 0; i < library.size(); i++) {
                    if (library[i].playlistName == nameInput) {
                        nameExists = true;
                        break;
                    }
                }
                
                if (nameExists) {
                    cout << "A playlist named \"" << nameInput << "\" already exists!\n";
                } else {
                    PlaylistPair newPair;
                    newPair.playlistName = nameInput;
                    newPair.playlistData = Playlist(); 
                    library.push_back(newPair);
                    cout << "Playlist \"" << nameInput << "\" created successfully!\n";
                }
                break;
            }
                
            case 12: {
                cout << "Enter the name for the new copied playlist: ";
                getline(cin, nameInput);
                
                bool nameExists = false;
                for (size_t i = 0; i < library.size(); i++) {
                    if (library[i].playlistName == nameInput) {
                        nameExists = true;
                        break;
                    }
                }
                
                if (nameExists) {
                    cout << "Error: Destination playlist name already taken.\n";
                } else {
                    PlaylistPair copiedPair;
                    copiedPair.playlistName = nameInput;
                    copiedPair.playlistData = Playlist(library[activeIndex].playlistData);
                    
                    library.push_back(copiedPair);
                    cout << "Copied contents of \"" << library[activeIndex].playlistName << "\" into new playlist \"" << nameInput << "\".\n";
                }
                break;
            }
                
            case 13: {
                cout << "Enter the name of the playlist to switch to: ";
                getline(cin, nameInput);
                
                int foundIndex = -1;
                for (size_t i = 0; i < library.size(); i++) {
                    if (library[i].playlistName == nameInput) {
                        foundIndex = i;
                        break;
                    }
                }
                
                if (foundIndex == -1) {
                    cout << "Playlist \"" << nameInput << "\" not found!\n";
                } else {
                    activeIndex = foundIndex;
                    player.loadPlaylist(library[activeIndex].playlistData); 
                    cout << "Switched active environment context to \"" << library[activeIndex].playlistName << "\".\n";
                }
                break;
            }
                
            case 14:
                cout << "--- AVAILABLE PLAYLISTS IN LIBRARY ---\n";
                for (size_t i = 0; i < library.size(); i++) {
                    cout << " * " << library[i].playlistName << " (Size: " << library[i].playlistData.getSize() << " tracks)\n";
                }
                cout << "--------------------------------------\n";
                break;

            case 15:
                cout << "Enter target text filename to save to (e.g., pop.txt): ";
                getline(cin, filenameInput);
                savePlaylistToFile(filenameInput, library[activeIndex].playlistData);
                break;

            case 16: {
                cout << "Enter source text filename to load from (e.g., classic.txt): ";
                getline(cin, filenameInput);
                
                library[activeIndex].playlistData = Playlist(); 
                loadPlaylistFromFile(filenameInput, library[activeIndex].playlistData);
                
                string newPlaylistName = filenameInput;
                size_t extensionPos = newPlaylistName.find(".txt");
                if (extensionPos != string::npos) {
                    newPlaylistName = newPlaylistName.substr(0, extensionPos);
                }
                
                library[activeIndex].playlistName = newPlaylistName;
                player.loadPlaylist(library[activeIndex].playlistData);
                break;
            }

            case 17: { // <-- DUAL SYNC RENAME CASE
                cout << "Enter new name for this playlist: ";
                getline(cin, nameInput);

                // Validation check: Make sure they aren't renaming it to something that already exists in memory
                bool nameExists = false;
                for (size_t i = 0; i < library.size(); i++) {
                    if (library[i].playlistName == nameInput) {
                        nameExists = true;
                        break;
                    }
                }

                if (nameExists) {
                    cout << "Error: A playlist named \"" << nameInput << "\" already exists. Name unchanged.\n";
                } else {
                    string oldName = library[activeIndex].playlistName;
                    
                    // Generate prospective old and new filenames
                    string oldFilename = oldName + ".txt";
                    string newFilename = nameInput + ".txt";

                    // Check if a physical backup file exists on disk
                    std::ifstream fileCheck(oldFilename);
                    if (fileCheck.good()) {
                        fileCheck.close(); // Close file stream before renaming
                        
                        // Physically change the file name on the hard drive
                        if (std::rename(oldFilename.c_str(), newFilename.c_str()) == 0) {
                            cout << "[Local Drive] Automatically renamed storage file \"" << oldFilename 
                                 << "\" to \"" << newFilename << "\".\n";
                        }
                    } else {
                        fileCheck.close(); // Safeguard cleanup
                    }

                    // Complete the runtime memory rename
                    library[activeIndex].playlistName = nameInput; 
                    cout << "Playlist \"" << oldName << "\" has been renamed to \"" << nameInput << "\" inside active memory!\n";
                }
                break;
            }
                
            case 0:
                cout << "Exiting Music Player. Goodbye!\n";
                break;
                
            default:
                cout << "Invalid choice. Please select an option from 0-17.\n";
        }
    }
    return 0;
}