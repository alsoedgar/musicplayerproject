#include "songs.h"
#include <iostream>
#include <string>

using std::cout;
using std::string;

Song::Song(string songName, string artist, int duration){
    this -> songName = songName;
    this -> artist = artist;
    //set duration to prevent garbage memory values
    this -> duration = (duration > 0) ? duration : 0;
}

string Song::getArtist(){
    return artist;
}
void Song::setArtist(string artist){
    this->artist = artist;
}

string Song::getSongName(){
    return songName;
}

void Song::setSongName(string songName){
    this -> songName = songName;
}

int Song::getDuration(){
    return duration;
}

void Song::setDuration(int duration){
    if(duration <= 0){
        return;
    }
    this -> duration = duration;
}

void Song::displaySongInfo(){
    cout << "Song: " << songName;
    cout << " - Artist: " << artist;
    cout << " - Duration: " << duration << "\n";
}
