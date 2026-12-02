# Advent of Code 2026
Welcome to my Advent of Code repository! Here, I will upload my programs to solve the puzzles.

My goal for this year is to try to relearn C. All my past AoC have been written using Python to focus on write few program lines. This time, I will try to focus on learning again.

## Day impressions
### Day one
First day done! This one was pretty easy and it's normal since it's the first one. I think this could be done in very few lines in Python, but as I'm relearning C, this is another story.

I completely forgot basic C stuff like reading files and thought in approaches more C++ like. This first day is completely unoptimized, but that's part of the learning process!
For this day, I would like to redo it reducing time and space complexity, since stuff like phase two code could be reused from phase one somehow. I'll figure it out these days.

---

After some changes, I managed to reduce the duplicated sequence of if-elses between phase one and two and convert them into a function depending on the comparator sign. It's a small step. Still need to do a lot of improvements with the algorithm in general since it loops through the file many times: line count, struct initialization (not with file but still does N iterations) and the classification algorithm. I think the main part is $O(N)$ and that could be reduced.