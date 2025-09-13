
Name:- Swaraj kumar
Roll No:- 2025202016
Prog:- Mtech-CSIS..



**Q1 Seam Carving Image Resizing**

* what ?:->*This program changes the size of an image but keeps the important parts safe. It finds lines in the image with the least important pixels (called seams) and removes them to reduce width and height without messing up the main content.

  > How does it work?
        > First, it calculates the "energy" map to know which parts are important (using edges).
        > Then it finds seams with the lowest energy going vertically and horizontally.
       >  It removes those seams one by one to make the image smaller.
        > The image is shown during resizing with the seams highlighted so you can see what’s being removed.


   >  Problems I faced
        > I used dynamic arrays (new int[...]) to store seams but had crashes and errors because:
       >  Sometimes I accessed places outside the array size (out of bounds).
       >  Mixed up sizes for vertical and horizontal seams (they need different array lengths).
       >  Fixed these by carefully matching array sizes and making sure seam-finding showed the right seams.


    **How to run**
        > Compile this command:
            g++ <filename>.cpp -o q1 `pkg-config --cflags --libs opencv4`

 ** Run example:**
./q1 sample1.jpeg 900(height) 900(width)

The output image will be saved in the folder sample_output as final_updatedimage.jpg.





...................................................................................................................................

# Question 2: Trie Harder  

This project is a **spell checker** built using a Trie (prefix tree).  
It can check if a word exists, suggest completions, and even suggest corrections.  

## What it can do  
- **Spell Check** → Tells if a word is in the dictionary (1 = yes, 0 = no)  
- **Autocomplete** → Shows words that start with the given letters  
- **Autocorrect** → Suggests words within 3 edits (insert, delete, replace)  

## How to run  
1. Compile the code  
  
   g++ 2025202016_A1_Q2.cpp -o trie
> Run the program
./trie


> Give input as asked:  
    First: number of words in dictionary and number of queries
    Then: the dictionary words
    Finally: queries (with type and word)

> Input Types
  1 word → Spell Check
  2 prefix → Autocomplete
  3 word → Autocorrect

> Output
  Spell Check → 1 if found, else 0
  Autocomplete & Autocorrect → number of results + list of words (sorted)

**Example**
 * Input*
  10 4
  consider
  filters
  filers
  entitled
  tilers
  litter
  dames
  filling
  grasses
  fitter
  1 litter
  1 dame
  2 con
  3 filter
*Output*
  1
  0
  1
  consider
  5
  filers
  filters
  fitter
  litter
  tilers




  ...........................................................................................................................

  **Q3..Skyline Silhouette Problem**
This program helps track the shape of a skyline formed by rectangular banners or buildings. You can add or update banners and print the current silhouette whenever needed.

*How It Works*
   >  The program processes two types of queries:
    > > Update Banner (type 0): Add or update a banner with the format 0 left right height
   > Print Silhouette (type 1): Print the current skyline shape with the format 1
    > When you print the silhouette, it shows all the points where the height changes, making it easy to visualize the skyline outline.

Example
Input:
8
0 0 5 10
0 2 7 15
0 6 9 18
1
0 2 7 20
1
0 5 15 25
1
Output:

0 10
2 15
6 18
9 0
0 10
2 20
7 18
9 0
0 10
2 20
5 25
15 0

**How to Use**
  > Compile the program:
        g++ 2025202016_A1_Q3.cpp -o skyline
 >  Run the program:
      ./skyline


**Important Assumption....**
The program efficiently handles up to 100,000 queries
All coordinates are integers between 0 and 1,000,000,000
Heights are also integers between 0 and 1,000,000,000
When banners overlap, the taller height wins at each position
The output shows only points where the height changes from the previous position