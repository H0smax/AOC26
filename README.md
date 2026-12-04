# Advent of Code 2026
Welcome to my Advent of Code repository! Here, I will upload my programs to solve the puzzles.

My goal for this year is to try to relearn C/C++ or even learn other languages. All my past AoC have been written using Python to focus on write few program lines. This time, I will try to focus on learning again.

## Day impressions
### Day one
First day done! This one was pretty easy and it's normal since it's the first one. I think this could be done in very few lines in Python, but as I'm relearning C, this is another story.

I completely forgot basic C stuff like reading files and thought in approaches more C++ like. This first day is completely unoptimized, but that's part of the learning process!
For this day, I would like to redo it reducing time and space complexity, since stuff like phase two code could be reused from phase one somehow. I'll figure it out these days.

---

After some changes, I managed to reduce the duplicated sequence of if-elses between phase one and two and convert them into a function depending on the comparator sign. It's a small step. Still need to do a lot of improvements with the algorithm in general since it loops through the file many times: line count, struct initialization (not with file but still does N iterations) and the classification algorithm. I think the main part is $O(N)$ and that could be reduced.

### Day two
I'm happy with the small improvements between day one and two. I could reuse a few lines to read the file but also managed to do this day in one file read. For part two I was thinking about reading the file again to prepare some kind of sorting, but it was easier to do just counting frequencies and doing some math behind. This, way, I got $O(N)$ for the first part and $O(6)$ for the second one.

The part that I like less from the code is the big switch just to assign an index. I could try to do some sort of mapping and make the code a bit cleaner.

These two days are related to counting amounts of items. A friend told me that a hash table could be a better option for this kind of puzzle. Next time, I'll try to implement it if the situation fits.

### Day t(h)ree
Today was a long day. I've been busy and had to do the puzzle in between other tasks. This time, as my first thought was to use dynamic arrays, decided to go with C++ instead of C and use the well-known vectors. The algorithm for part one was pretty easy to do, but the hard time came with the second puzzle. I thought the second part would be related to grid with border wrapping, but the rotated squares hit me very hard.

First, I thought about working with angles an a lot of math. Then, I tried with displacements. Then, came back to angles and so on for the rest of the day. I managed to figure that I've been spending too much time for the algorithm but the real problem was the limit I choose in a for loop. Just that. Changed that limit and worked correctly.

I'm sure there are better and more optimized ways to do these puzzles, but I'm happy to solve them with my own head. At least, I got a cool visualization in terminal for the second part.

Note for me: I need to update Makefile to allow C++ files. I've been compiling manually this time.

### Day four
At the start of the problem I really missed Python. Doing whatever I needed with lists, sorting, swapping, etc. in a single line makes the work easier. This time I also decided to go with C++ to keep using dynamic vectors and force myself to avoid falling in the confort zone with Python.

I started to think about making classes. Organizing code and making it more modular. It was a relief that I didn't. The second part wasn't about the instructions themselves, but the same counter as first one. In fact, I didn't write any code for the second part. Just modified the file to remove the newlines (and I hope most of the people did the same). The algorithm for this puzzle was pretty hard to figure. My first thought was: "What if I use my ASIC from my final degree project to solve it?" I did some architectures in the past to accelerate dynamic programming, and the main problem was related to the Longuest Common Subsequent. But this case is the opposite, the alphabet is different and it would take some days to modify, so I chose software over hardware.

Then, I thought about relations between the number of ? and the number of fixed letters. There could be an approach using them, but I thought it would be really hard do follow. Then, I went with the idea of dynamic programming: what if I read each position incrementally and compare with the already done barcode? This could be a nice approach, but I felt like the time complexity would increase a lot, since each iteration involves reading all past elements.

The final approach was a bit harder to understand and very risky for the second part. If the second part were about modifying the instruction, wrapping or considering the value of the color, then I would need to redo the code again.
The algorithm considers the minimum length of the instruction and then check if any letter overlaps in that length, looping until all the letters have their corresponding location. In case there is overlap (i.e rvrb and length 1, after checking r, v has no space so it overlaps with r in the vector. Or length 2, when checking b, it takes the same place as v, so the overlap makes that length not valid). ?'s are not swapped with a letter if not needed. Instead, they are just elements on the vector that are swapped just if a letter takes their position.

TLDR: It was a hard morning, but I'm happy with the result. 