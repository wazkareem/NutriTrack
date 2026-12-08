NUTRITRACK
==========
A C++ console program for adults who want to monitor weekly calorie intake and daily protein intake.

PURPOSE AND FEATURES
--------------------
- Estimate daily maintenance calories (TDEE) from weight, height, age, sex and activity.
- Set a daily protein target of 0.7 g per pound of body weight.
- Log or edit seven days of calories and protein, view totals and goal status, and attempt to save progress between runs.
- Reject invalid input and malformed saved records.

SELECTED COURSE TOPICS
----------------------
- Data, input and expressions: cin, cout, variables, arithmetic, unit conversion
- Decisions and validation: if/else, range and type checks, goal comparisons
- Repetition: while menu/input loops and for loops over days
- Functions and decomposition: readNumber, calculateTDEE, getProfile, displayReport, loadData, saveData
- Arrays: days[7] and intake[7][2], indexed editing and accumulation
- File processing: ifstream/ofstream, open/read/write/close checks

RUN INSTRUCTIONS
----------------
* Use a C++11 or newer compiler. In a terminal in this folder:
g++ -std=c++11 -Wall -Wextra -pedantic projectcode.cpp -o nutritrack
./nutritrack

* cpp.sh & run code manually

* [Press this to use the website version](https://wazkareem.github.io/NutriTrack/)


CALCULATIONS
------------
Mifflin–St Jeor: BMR = 10 × kg + 6.25 × cm − 5 × age + 5 (male equation) or −161 (female equation). Activity factors: 1.2, 1.55, 1.725, 1.9. TDEE = BMR × activity factor. Weekly maintenance = TDEE × 7. Protein target = pounds × 0.7.

Weekly status is GREEN when intake is between maintenance minus 2,000 and maintenance inclusive, RED otherwise. Daily protein status is GREEN at or above the target, RED below. These are chosen tracking thresholds, not medical judgments. The maintenance estimate is approximate.

EXAMPLE WORKFLOW
----------------
Use fictional data: 185 lb, 70 inches, 19 years, male equation (1), active (3). Log a day with menu option 1, enter 2900 calories and 140 g protein, view report (3), save and exit (5). Reopen to verify the entry remains. Saving and reloading on the current local setup still needs verification. See TESTS.txt and the sample transcripts for actual test evidence.

LIMITATIONS
-----------
One profile and one week at a time. Starting a new week replaces the current week's records. Days are entered in order from Monday; there is no automatic calendar. The profile is stored locally in plain text; no encryption or backup. Weekly calorie status is shown only after seven days. 

ACKNOWLEDGMENTS
---------------
Course material: An Introduction to Programming with C++, 8th edition, chapters 3–14 as provided in COSC 175. BMR equation: Mifflin et al. (1990), https://doi.org/10.1093/ajcn/51.2.241. ChatGPT assisted with website creation

OPTIONAL WEBSITE
----------------
Open index.html in a browser. It demonstrates the project using editable fictional profile values and describes the C++ workflow. It is a separate demonstration and does not execute C++ or access nutrition.txt.
