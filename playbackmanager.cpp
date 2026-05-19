#include "playbackmanager.h"
#include <iostream>

using std::cout;
using std::endl;

PlaybackManager::PlaybackManager() : current(nullptr) {}

void PlaybackManager::loadPlaylist(Playlist& playlist) {
    current = playlist.getHead();
    if (current == nullptr) {
        cout << "\n[Notice] Loaded playlist is empty.\n";
    } else {
        cout << "\n[System] Playlist loaded successfully. Ready to play!\n";
    }
}

void PlaybackManager::nextSong(){
    if(current == nullptr || current->next == nullptr){
        cout << "\n[Notice] End of playlist. No song is in queue.\n";
        return;
    }

    history.push(current->mySong); //push song to history
    current = current->next;
    play();
}

//play the previous song from the order of playlist
void PlaybackManager::prevSong(){
    if(current == nullptr || current->prev == nullptr){
        cout << "\n[Notice] No previous structural tracks available.\n";
        return;
    }
    current = current->prev;
    play();
}

//play song the last song you played regardless of order of playlist
void PlaybackManager::goToPrevSong(){
    if(history.isEmpty()){
        cout << "\n[Notice] History is empty! Cannot backtrack.\n";
        return;
    }

    Song lastPlayed = history.top(); //get last song played
    history.pop(); //remove from history

    // Force current context to align with history backstep via search matching
    cout << "\n<<< [BACKTRACKING] Navigating history stack backward..." << endl;
    cout << "     Now Playing: " << lastPlayed.getSongName() << "\n" << endl;
}

void PlaybackManager::play(){
    if (current == nullptr){
        cout << "\n[Notice] Empty playlist! Nothing to play.\n";
        return;
    }

    // Media player accent frame
    cout << "\n[PLAYING] >>>> \"" << current->mySong.getSongName() << "\" by " 
         << current->mySong.getArtist() << endl;
}

void PlaybackManager::play(string title, Playlist& playlist){
    songNodes* temp = playlist.getHead();

    //locate song with the same name that you search for
    while(temp != nullptr){
        if(temp->mySong.getSongName() == title){
            // If something is actively playing, log it to history before leaping!
            if (current != nullptr) {
                history.push(current->mySong);
            }
            
            current = temp;
            cout << "\n[PLAYING] >>>> \"" << current->mySong.getSongName() << "\" by " 
                 << current->mySong.getArtist() << endl;
            return;
        }
        temp = temp->next;
    }
    //if song is not in playlist (looked through whole list and temp == null)
    cout << "\n[Error] Track \"" << title << "\" not found in this playlist!\n";    
}

void PlaybackManager::displayQueue(){
    songNodes *temp = current;

    if(temp == nullptr){
        cout << "\n========================================";
        cout << "\n   QUEUE DETAILS: Empty!";
        cout << "\n========================================\n";
        return;
    }

    cout << "\n========================================\n";
    cout << "   CURRENT AUDIO QUEUE ENGINE           \n";
    cout << "========================================\n";
    cout << " [ACTIVE] ";
    temp->mySong.displaySongInfo();
    temp = temp->next;

    if (temp != nullptr) {
        cout << "\n [UP NEXT]:\n";
        int index = 1;
        while(temp != nullptr){
            cout << "   (" << index << ") ";
            temp->mySong.displaySongInfo();
            temp = temp->next;
            index++;
        }
    } 
    else {
        cout << "\n [QUEUE STATUS]: End of Playlist reached.\n";
    }
    cout << "========================================\n";
}

void PlaybackManager::displayHistory() {
    // Delegate the printing task directly to your custom history stack object
    history.displayHistory();
}