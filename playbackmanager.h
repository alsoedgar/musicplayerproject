#ifndef PLAYBACKMANAGER_H
#define PLAYBACKMANAGER_H

#include "playlist.h"
#include "songnodes.h"
#include "historystack.h"
#include <string>

using std::string;

class PlaybackManager {
    private:
        songNodes* current;    // Tracks the actively playing track node
        HistoryStack history;  // Your custom memory stack for backward tracking

    public:
        PlaybackManager();

        // Attach a playlist to the active player engine
        void loadPlaylist(Playlist& playlist);
        
        // Navigation
        void nextSong();
        void prevSong();
        void goToPrevSong();
        void play();
        void play(string title, Playlist& playlist);
        void displayQueue();
        void displayHistory();
};

#endif