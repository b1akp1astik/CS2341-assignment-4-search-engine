# Assignment 4: Answers

**Complete this document, commit your changes to Github and submit the repository URL to Canvas.** Keep your answers short and precise.

Names of all team members:
Harley Gribble



Used free extension: [ ] 24 hrs or [ ] 48 hrs

[x] Early submission (48 hrs)

[x] Bonus work. Describe: +10 - speed of indexing, and accuracy of results, +2 corpus analytics - top terms (as many as user inputs), speeds of everything, total files etc., +2 random search result, +2 tf-idf search results ranking

Place [x] for what applies.


## Answers

### Project Management

Complete the tasks and planned completion columns **BEFORE** You start with 
coding!


Weekly milestones/tasks. Set out a plan at the beginning and then record when you got it done.

| Task        | Planned completion | Actual completion | Time spent in hrs by Trae |
| ----------- | :-----------------:| :---------------: | :--------------------: |
| implement map | Apr 9               | Apr 13             | 2                    | 
| test tree     | Apr 10         | APR 13                  | 1                    | 
| implement document parser| Apr 13 | apr 22               | 5                    | 
| build data base | Apr 14 | apr 23                        | 6                 | 
| implement query processor| Apr 18   | apr 23             | 10                    | 
| implement ui| Apr 19   | apr 23                          | 9                  | 
| create persistence| Apr 21    | apr 25                   | 8                    | 
| clean code and test| Apr 25      | apr 26                | 10                   | 
| write documentation| Apr 26    | apr 27                  | 8                   | 


### High-level Design of Solution

- Add a UML class diagram, etc.
- High-level pseudo code for each component.
- Located in "DESIGN.md"

### Used Data Structures
Explanation of what data structures are used where. For each, state
    - time and space complexity (Big-Oh),
    - why it is the appropriate data structure and what other data structure could have been used.

    Main: No data structures present.

    avl_tree: 3 of these trees are used to hold the index in the index_handler. The values are stored as a map which has an O(1) time complexity for retrieving data and inserting new elements with key. the tree itself has O(logn) time complexity for inserting and retrieving elements. These are appropriate for this situation bcause the entire purpose of the tree is insertion and data retrievel. being able to do both at the same speed without a slow down in either is ideal. a vector or a linked list could have been used to a similar but less effective sorted effect for the data.

    Index: holds the three avl trees for words orgs people. O(logn).

    Index Handler: holds the index struct. has three unordered maps mapping the words, orgs, and people to their counts. O(1) time complexity for insertion and retrievel with key. This is appropriate in this case because to allows me to quickly and effeciently grab the counts of the keys when I need them. returns a vector of the top 5 most common words, orgs, and people when requested by supersearch. this is appropriate for storing a set of ordered data. O(n) time complexity for search. o(1) complexity if the index is known or for insertion. a set or array or linked list can also replace the vectors and maps here but the quick retrievel would not be as effective.

    Document Parser: has a struct of stop words. these can be retrieved at O(1) time complexity by comparing words with the set of keys. Creates an unordered map of uuid's to document structs. has O(1) time complexity for insertion and retrievel with the uuid key. this is appropriate for quickly and effeciently getting the other information from the documents i need when printing search results etc. the articles hold a vector of orgs and people. has O(n) complexity for search and O(1) complexity if index is known or for insertion. a vector is appropriate in this situation for printing out the data for the articles.

    Query Processor: the query results are stored as an unordered map. it has O(1) complexity for insertion and retrievel with the key. this is appropriate in this situation for comparing the multimap avl tree with the input query search. it allows me to effectively comoare query with trees and evaluate the associated inverse doc freq and quickly check for matches. a vector of pairs would have given a similar result but the quick comparison would not have been easy. the serch results are passed back as a vector which has O(n) complexity for search and O(1) complexity if index is known or for insertion. a vector is appropriate in this situation for printing out the data for the articles and sorting the list by top 15.

    SuperSearch: a vector holds the search results here and the top most common words which has O(n) complexity for search and O(1) complexity if index is known or for insertion. a vector is appropriate in this situation for printing out the data for the articles and sorting the list by top.

    Details:
    insertion and deletion and search of trees are O(logn)
    insertion and retrievel of the unordered maps are O(1) with key o(n) if iterating
    the vectors are best case O(1) for access with index and worst O(n) for insert search and delete if iterating
    iterative operations (loops etc) throughout are O(n)


    a queue could potentially be used for building the indexes.
    I think you could potentially use a tree for the query processing as well. I read on using a parse tree but didnt figure out how to implement in time.
    Another idea i'd love to try given more time and skill is multithreading







### User Documentation
- What are the features of your software?
Features of Program:
Able to build index from JSON file directory.
functional not logic with ~
Able to cache a built index as a .txt  file to disk and rebuild at any future time even after program close
Word for word query searching that can check for Organizations and people detailed in document
Randomized search - returns 1 random article ad infinitum
stats print out - that details # words, people, organizations, session run time, times searched, random searches, and top x most common entries in each database
fully indefinite ui with return to previous screen options and quirky printouts
top 15 from search results based on Term Freq Inverse Doc Freq
Ability to print out and read a choice of any of the top 15 and even the random result.
ability to clear index from program or from disk and then rebuild - it even asks if youre sure.
ability to close program from ui.
Error catching.
Print outs of time taken for any time consuming processes in seconds
All single handedly solo built by me.
Quick. Last test took ~400 seconds to compile the full data set.
Also functions with a few command line arguments for starting UI, performing a search, and building an index and saving to disk.

- Describe how to use the software.
Instructions:
Program takes 1 to 2 command line arguments:
with 1 argument you can enter:
"ui" to start the UI, however without an index cached you will not be able to search.
"a path to directory" to start the ui automatically passing a path to the data set to build index from
with 2 arguments you can enter:
"index" and "a path to directory" to automatically build and cache index
"query" and "your desired search" to automatically build index from cache and perform the search.
"ui" and "a path to directory" to start the ui and pass a directory to build index from

once the ui is started the use is very intuitive and instructions are clearly displayed and menu options apparent
you must build the index before searching but the ui will tell you that if you try to do anything else.

for queries:
you can enter words orgs and people in any order. for orgs you must enter as an example "ORGS:facebook" (you dont have to search for facebook) the "ORGS:" is case sensitive and there can not be any spaces. the colon ":" is required. for multi word orgs use "_" instead of spaces. for people you must enter "PEOPLE:taylor_swift" (you dont have to search taylor swift). the "PEOPLE:"is case sensitive and there cant be any spaces. the colon ":" is required. for multi word names use "_" instead of spaces. nothing else is case sensitive. anything seperated by a space will be treated as an and function. there is also a not functionality. entering "~" at the start of any word will exclude any documents that it is present in from the search. this only works with words. you cant exclude ORGS or PEOPLE.

- Some example queries with the results.
ORG:facebook - should return all articles that contain the org facebook
PEOPLE:taylor_swift - should return all articles that contain the person taylor swift
big red horse - should return all articles that contain big and red and horse.
ORG:facebook PEOPLE:cramer ftc - returns all articles thet contain the org facebook and the person cramer and the word ftc
reuter ~share - this will return all docs that contain word reuter but not share


query: taylor swift music 
result:
Processing query
Query complete.
18 results found in 0.00258631 seconds

Displaying top 15 results: 
1. "Facebook, Sony/ATV sign music licensing deal by 
2. "Sony/ATV and Facebook sign music licensing deal by Michelle Castillo
3. "Facebook, Sony/ATV sign music licensing deal by 
4. "Facebook, Sony/ATV sign music licensing deal by 
5. "Taylor Swift’s phrase ‘haters gonna hate’ is too banal to be copyrighted, judge declares by 
6. "Hip-hop beats rock to become America’s favorite music genre by David Reid
7. "Hip hop and R&B surpass rock as biggest U.S. music genre by 
8. "Hip hop and R&B surpass rock as biggest U.S. music genre by 
9. "Hip hop and R&B surpass rock as biggest U.S. music genre by 
10. "'The Greatest Showman' swings to top of Billboard 200 chart by 
11. "How Spotify, Apple Music, can pay musicians more-commentary by Kabir Sehgal
12. "'The Greatest Showman' swings to top of Billboard 200 chart by 
13. "What Reviewers Are Saying About Apple HomePod by Jonathan Vanian
14. "Kendrick Lamar, Bruno Mars off to good start at Grammy awards by 
15. "Kendrick Lamar gets Grammy ovation - and five awards by 

what else can I help you with?
1. View article
2. Perform another search
3. Return to main menu
Please enter a number: 

query: ORG:facebook PEOPLE:cramer ftc
result:
Processing query
Query complete.
540 results found in 0.00363503 seconds

Displaying top 15 results: 
1. "Celgene Corporation to Announce Fourth Quarter and Full-Year 2017 Results on January 25, 2018 by cnbc.com
2. "Facebook case study shows how much its ad targeting tools helped Libertarian candidate Gary Johnson by 
3. "Facebook tells Senate its software recommended Russian propaganda by John Shinal
4. "Facebook to overhaul news feed by 
5. "Zuckerberg's 2018 personal challenge focuses on Facebook by 
6. "I took a long break from Facebook, here's why I'm coming back COMMENTARY by Sameepa Shetty
7. "Facing critics, Facebook wants feeds to be more 'meaningful' by cnbc.com
8. "Nearly 70 percent of people are worried about fake news as a ‘weapon,’ survey says by Lucy Handley
9. "Cramer's Stop Trading: Facebook is what FAANG's about by 
10. "Olympics - Injury robs Pyeongchang of teen slopestyle phenom Sildaru by 
11. "A Facebook engineer invented a new unit of time by 
12. "US STOCKS-Wall St set to dip at open, Apple likely to weigh by Reuters Editorial
13. "UK's May seeks to harness investor power in fight against online extremism by 
14. "What’s News: Business & Finance by wsjcom
15. "Facebook Earnings: What to Watch by Deepa Seetharaman

what else can I help you with?
1. View article
2. Perform another search
3. Return to main menu
Please enter a number: 

query: australia ORG:reuters
result:
Processing query
Query complete.
986 results found in 0.02262 seconds

Displaying top 15 results: 
1. "BRIEF-Skyfii Signs 3-Year Master Service Agreement with HSBC Australia by Reuters Editorial
2. "FACTBOX-Cricket-Fifth Ashes test in Sydney by 
3. "BRIEF-Commonwealth Bank Of Australia ‍Appoints Matt Comyn As CEO by Reuters Editorial
4. "BRIEF-Canadian Solar, Photon Energy To Partner To Develop 1.14 Gwp Solar Projects In Australia by 
5. "BRIEF-S&P Says Australia Ratings Affirmed At 'AAA/A-1+;Outlook Remains Negative ‍​ by Reuters Editorial
6. "BRIEF-Amazon Music Unlimited Coming To Australia, New Zealand On Feb. 1 by Reuters Editorial
7. "BRIEF-Wattle Health Australia ‍Secures Order From India For Its Natural Baby Food Range​ by Reuters Editorial
8. "BRIEF-Commonwealth Bank Of Australia Responds to media speculation by Reuters Editorial
9. "BRIEF-Bod Australia ‍Signs Agreement With Manuka Pharma To Develop & Manufacture Hemp Honey Product Line​ by Reuters Editorial
10. "BRIEF-Wanda Hotel Development Announces Disposal Of Australia Property Projects For A$315 Mln by Reuters Editorial
11. "BRIEF-Yojee Partners With Sinotrans Integrated Logistics Australia by Reuters Editorial
12. "BRIEF-ANZ Says UDC Sale To HNA Not Proceeding by Reuters Editorial
13. "Cricket-MCG gets official ICC warning for 'poor' pitch by 
14. "BRIEF-Tian An Australia Terminates Xiangyu Agreement by Reuters Editorial
15. "BRIEF-Growthpoint Properties Australia Sets Issue Price Of Securities To Be Issued Under Its DRP by Reuters Editorial

what else can I help you with?
1. View article
2. Perform another search
3. Return to main menu
Please enter a number: 

query: reuter
result:
1. "BRIEF-Kewaunee Scientific Q3 Earnings Per Share $0.31 by Reuters Editorial
2. "BRIEF-Francesca’s Sees Q4 2017 GAAP Earnings Per Share $0.07 To $0.11 by Reuters Editorial
3. "BRIEF-Strax Ab Result For Period Jan 1 - Dec 31 2017 amounted to 0.03 Euros Per Share​ by Reuters Editorial
4. "German firms doing business in UK gloomy about Brexit - survey by Reuters Editorial

query: reuter ~share
result:
Displaying top 15 results: 
1. "German firms doing business in UK gloomy about Brexit - survey by Reuters Editorial

### Performance
- Provide statistics (word counts, timing, etc) for indexing all documents (or as many as you can in a reasonable amount of time).

Time to compile full data: (Time: 470.339 seconds)

Stats printout from program:
// This is where the numbers are.
306188 files have been processed into:
427339 words
646848 people
1040662 organizations
This session has been running for 580.719 seconds
// Top Words:
1. reuter with 184250 entries.
2. report with 163896 entries.
3. compani with 158659 entries.
4. year with 136130 entries.
5. sourc with 114399 entries.
// Top People:
1. donald-trump with 16465 entries.
2. trump with 14722 entries.
3. theresa-may with 1867 entries.
4. kim-jong-un with 1566 entries.
5. mark-zuckerberg with 1508 entries.
// Top Organizations:
1. reuters with 162074 entries.
2. eikon with 38689 entries.
3. reuters-staff with 25463 entries.
4. nyse with 10224 entries.
5. gdynia-newsroom with 8982 entries.

searched: reuters PEOPLE:donald-trump
184234 results found in 1.34199 seconds

Caching completed in 26.7119 seconds

Time to build database from disk: (Time: 36.2597 seconds)



### Bonus Work
Did you attempt any bonuses? If so, please give a brief description of what you did.

   > +10 - speed of indexing, and accuracy of results
   +2 corpus analytics - top terms (as many as user inputs), speeds and timing of everything, total terms, total searches
   +2 term frequency-inverse doc frequency search results ranking implementation
   +2 random search result (googles feeling lucky)
   +2 ability to print articles out to read
   Early submission/solo work/unused extensions

