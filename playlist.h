#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "songs.h"
#include "songnodes.h"
#include <string>

using std::string;

class Playlist {
    private:
        songNodes *head;
        songNodes *tail;
        int size;
        
    public:
        //default constructor
        Playlist();

        //rule of three: copy assignent constructor, copy constructor, and destructor
        ~Playlist();
        Playlist(const Playlist& otherPlaylist);
        Playlist& operator=(const Playlist& otherPlaylist); 

        //modification methods 
        void addSong(Song newSong);
        void removeSong(string title);
        
        //utility methods
        void displayAll();
        int getSize();
        bool searchSong(string title);

        // Getter to let the PlaybackManager see where the list starts
        songNodes* getHead() const;
};

#endif