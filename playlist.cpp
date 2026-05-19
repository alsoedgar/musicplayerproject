#include "playlist.h"
#include <iostream>

using std::cout;
using std::endl;

Playlist::Playlist() : head(nullptr), tail(nullptr), size(0){}

Playlist::~Playlist(){
    songNodes* temp = head;
    songNodes* tempNext;

    //skips if playlist is empty, traverses through the list and frees elements
    while(temp != nullptr){
        tempNext = temp->next;
        delete temp;
        temp = tempNext;
    }

    //saftey before destruction
    head = nullptr;
    tail = nullptr;
    size = 0;
}

    //copy constructor that works when creating new 'Playlist' class
Playlist::Playlist(const Playlist& otherPlaylist){
    //wipe slate for new copy
    this->head = nullptr;
    this->tail = nullptr;
    this->size = 0;
    
    songNodes* temp = otherPlaylist.head;

    //skips playlist if empty, traverses through playlist and makes a copy of each song one by one
    while(temp != nullptr){
        this->addSong(temp->mySong);
        temp = temp->next;
    }
}

    //copy assignment constructor that works once assigning an already made 'Playlist' class
Playlist& Playlist::operator=(const Playlist& otherPlaylist){

    //self-assignment shield, make sure we don't clean up the same list we are copying
    if (this == &otherPlaylist) {
        return *this;
    }

    //destructor logic to reset playlist 
    songNodes* temp = head;
    songNodes* tempNext;

    //skips if playlist is empty, traverses through the list and frees elements
    while(temp != nullptr){
        tempNext = temp->next;
        delete temp;
        temp = tempNext;
    }

    //wipe the slate clean, so adding songs doesn't access nullptr
    head = nullptr;
    tail = nullptr;
    size = 0;

    //copy constructor logic to copy all the songs in the list and link them
    songNodes* copyTemp = otherPlaylist.head;

    //skips playlist if empty, traverses through playlist and makes a copy of each song one by one
    while(copyTemp != nullptr){
        this->addSong(copyTemp->mySong);
        copyTemp = copyTemp->next;
    }

    return *this;
}

void Playlist::addSong(Song newSong){

    //add first song
    if(head == nullptr){
        songNodes *song = new songNodes(newSong);
        head = song;
        tail = song;
    }
    //add songs after song
    else{
        songNodes *song = new songNodes(newSong);
        song->prev = tail;
        tail->next = song;
        tail = song;
    }
    //increase size of playlist
    size++;
}

void Playlist::removeSong(string title){
    songNodes* temp = head;
    songNodes* tempNext;
    songNodes* tempPrev;

    //locate song with the same name that you search for
    while(temp != nullptr){
        if(temp->mySong.getSongName() == title){
            break;
        }
        temp = temp->next;
    }
    //if song is not in playlist (looked through whole list and temp == null)
    if (temp == nullptr){
        cout << "\n[Notice] Could not find \"" << title << "\" in this playlist.\n"; // Improved UI notice
        return;
    } 

    //delete song if it's the only song in playlist
    if(temp == head && temp == tail){
        delete temp;
        head = nullptr;
        tail = nullptr;
        size--;
        cout << "\n[Success] \"" << title << "\" removed. Playlist is now empty.\n"; // Improved UI feedback
        return;
    }
    else if(temp == head){
        tempNext = temp->next;
        tempNext->prev = nullptr;
        delete temp;
        head = tempNext;
        size--;
        cout << "\n[Success] Removed first track: \"" << title << "\".\n"; // Improved UI feedback
        return;
    }

    //delete song if at the end of playlist
    else if(temp->next == nullptr){
        tempPrev = temp->prev;
        tempPrev->next = nullptr;
        tail = tempPrev; //update tail (new end of list)
        delete temp; 
        size--;
        cout << "\n[Success] Removed last track: \"" << title << "\".\n"; // Improved UI feedback
    }

    //delete song if in the middle
    else{
        tempPrev = temp->prev;
        tempPrev->next = temp->next;
        tempNext = temp->next;
        tempNext->prev = tempPrev;
        delete temp;
        size--;
        cout << "\n[Success] Removed \"" << title << "\" from the playlist.\n"; // Improved UI feedback
    }
}

void Playlist::displayAll(){
    songNodes *temp = head;
    
    // Improved UI: Wrapped playlist contents in a clean header/footer frame
    cout << "\n--- CURRENT PLAYLIST TRACKS (" << size << " Total) ---\n";
    
    if (temp == nullptr) {
        cout << "  (No tracks currently in this playlist)\n";
    } else {
        int trackNum = 1;
        while(temp != nullptr){
            cout << " " << trackNum << ". ";
            temp->mySong.displaySongInfo();
            temp = temp->next;
            trackNum++;
        }
    }
    cout << "------------------------------------------------\n";
}

int Playlist::getSize(){
    return size;
}

bool Playlist::searchSong(string title){
    songNodes* temp = head;

    //locate song with the same name that you search for
    while(temp != nullptr){
        if(temp->mySong.getSongName() == title){
            return true;
        }
        temp = temp->next;
    }
    //if song is not in playlist (looked through whole list and temp == null)
    return false;
}

songNodes* Playlist::getHead() const {
    return head;
}