#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include "playlist.h"
#include <string>

using std::string;

// Saves the given playlist data structure to a plain text file
void savePlaylistToFile(string filename, Playlist& playlist);

// Loads tracks from a plain text file directly into your playlist object
void loadPlaylistFromFile(string filename, Playlist& playlist);

#endif