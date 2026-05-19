#ifndef SONGS_H
#define SONGS_H
#include <string>
using std::string;

class Song{
    private:
        string songName;
        string artist;
        int duration;

    public:
        Song(string songName = "", string artist = "", int duration = -1);
        string getArtist();
        void setArtist(string artist);
        string getSongName();
        void setSongName(string songName);
        int getDuration();
        void setDuration(int duration);
        void displaySongInfo();
};

#endif 