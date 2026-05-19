#ifndef SONGNODES_H
#define SONGNODES_H
#include <iostream>
#include <string>
#include "songs.h"

    struct songNodes{
        Song mySong;
        songNodes *next;
        songNodes *prev;
        songNodes(Song mySong);
    };

#endif