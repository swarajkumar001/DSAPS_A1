
#include <bits/stdc++.h>

#include <iostream>
#include <string> 

using namespace std;

 struct Node
 {
    Node *link[26]={NULL};
    bool flag=false;
    
    bool containKey(char ch){
         return link[ch-'a']!=NULL;
    }

    void put(char ch,Node *node){
        link[ch-'a']=node;
       
    }

    Node *get( char ch){
       return link[ch-'a'];

    }



    // it is running at the end of string.... and denoting its the end of the letter 
    void setEnd(){
       flag=true;
    }

    bool isEnd(){

      return flag;

    }

    // autocpmlete finder.....

    
    


 };

 

class Trie {
private:
    Node* root;


    void autohelper(Node* node, string answer[], string prefix, int& counter)
    {
        if( node ->isEnd())
        {
            if(counter < 1000)
            {
                answer[counter] = prefix;
                counter++;
            }
            else
            {
                return;
            }
        }

        for(int i=0;i<26;i++)
        {
            if(node -> link[i])
            {
                char curr = 'a' + i;
                autohelper(node->link[i],answer,prefix + curr, counter);
            }
        }
    }

public:

Trie(){
        root = new Node();
    }

   // performing insertion function in the trie......
    void insert( string word){

        Node *node=root;
        for(int i=0;i<word.length();i++){
            if( !node->containKey(word[i])){
                node->put(word[i],new Node());
            }
        
        //moves to the reference trie...
       node= node->get(word[i]);
        }

        node->setEnd();
    }




    // checking if the letter is persent or not .....
    bool search (string word){
       Node *node=root;
       for(int i=0;i<word.length();i++){
        if(!node->containKey(word[i])){
            return false;
        }
        node=node->get(word[i]);
       }

       return node->isEnd();


    }




    // checking if the letter is persent or not with the given prefix....
   bool startwith( string prefix){
    Node *node=root;

    for(int i=0;i<prefix.length();i++){
        if(!node->containKey(prefix[i])){
            return false;
        }

        node=node->get(prefix[i]);
    }

    return true;
      

   }





   /// autocomplete
   void autocomplete(string answer[],string prefix,int &counter)
    {
        Node* node = root;
        counter = 0;

        for(char ch : prefix)
        {
            int index = ch - 'a';
            if(!node -> link[index])
            {
                return;
            }
            node = node -> link[index];
        }


        autohelper(node,answer,prefix,counter);
    }
 };








int main(){

    Trie trie;

    int n;  // how many strings i have to insert....
    int q;  // how many query we have to run.....

    cin>>n>>q;

   // Insert n string first in the trie....

   for(int i=0;i<n;i++){

    string word;
    cin>> word;
    trie.insert(word); // put the each string in the trie....
   }

   cout<<endl;
   
   int Querychecksign[1000];  //for a(i)....
   string checkstring[1000];  // check for the string...


   for(int i=0;i<q;i++){  // put the querysign along with the querystring ...
    cin>>Querychecksign[i]>>checkstring[i];
   }

   for(int i=0;i<q;i++){

    if(Querychecksign[i]==1){  // sign 1 is for speel check whether it is persent or not.....
        if(trie.search(checkstring[i])==1){  
            cout<<"1"<<endl;  //if string is persent return 1 
        }
        else{
            cout<<"0"<<endl;  // if string is not persent then return 0..
        }
      

     }


    else if(Querychecksign[i]==2){  // sign 2 is for Autocomplete: 
                                     //Find all the words in the dictionary which begin with the given input.
        
        string answer[1000];
        int counter=0;

        trie.autocomplete(answer,checkstring[i],counter);

        cout << counter << endl;
            for (int j = 0; j < counter; j++) 
            {
                cout << answer[j] << endl;
            }
        


     }


    



    // autocorret..........
    else if (Querychecksign[i]==3){

     }



     else{
        cout<<"Whatever query you have put to check that is invalid .. choose between 1 2 and 3 "<<endl;
     }



   }




return 0;
}
