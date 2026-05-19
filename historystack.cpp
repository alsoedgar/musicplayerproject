#include "historystack.h"
#include <iostream>
#include <string>

using std::cout;
using std::endl;

HistoryStack::HistoryStack() : topNode(nullptr){}

HistoryStack::~HistoryStack(){
    while (!isEmpty()){
        pop();
    }
}

bool HistoryStack::isEmpty(){
    return topNode == nullptr; //check to see if history is empty (nullptr == nullptr?)
} 

//Core stack operations for a stack

//add song to top of stack/history
void HistoryStack::push(Song newSong){
    StackNode *newNode = new StackNode(newSong); 
    
    newNode->next = newNode; //link new song to the top
    newNode = topNode; //make the top the new song
}

void HistoryStack::HistoryStack::pop(){
    if(isEmpty()){
        return;
    }

    StackNode *temp = topNode;
    topNode = temp->next; // move\disconnect oldTop  
    delete temp; //free old top node
}

//peek at the song
Song HistoryStack::HistoryStack::top(){
    if(!isEmpty()){
    return topNode->songData;
    }

    return Song("", "", -1); //Return placeholder if empty
}
void HistoryStack::displayHistory() {
    if (isEmpty()) {
        std::cout << "No listening history yet!" << std::endl;
        return;
    }

    // 1. Create a temporary stack to hold the songs we pop off
    HistoryStack tempStack;

    cout << "LISTENING HISTORY (Most Recent First)" << endl;

    // 2. Loop through the original stack, print the top, and move it to temp
    while (!this->isEmpty()) {
        Song currentSong = this->top();
        currentSong.displaySongInfo();

        tempStack.push(currentSong);
        this->pop(); // Temporarily removing it so we can see the next song down
    }

    // 3. Pour all the songs back into the original stack to restore its state
    while (!tempStack.isEmpty()) {
        this->push(tempStack.top());
        tempStack.pop();
    }
    
    cout << endl;
}