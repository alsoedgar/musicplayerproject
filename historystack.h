#ifndef HISTORYSTACK_H
#define HISTORYSTACK_H
#include "songs.h"

struct StackNode{
    Song songData;
    StackNode* next;
    StackNode(Song mySong) : songData(mySong), next(nullptr){}
};

class HistoryStack{
    private:
        StackNode* topNode; //points to the top of the stack
    public:
        HistoryStack();
        ~HistoryStack();

        //Core stack operations for a stack
        void push(Song newSong);
        void pop();
        Song top();
        bool isEmpty(); 
        void displayHistory();
};

#endif 