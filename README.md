# Annex_Assessment_Patrick_Mvuma

## Running Instructions

### 1. pth_factor.c
Compile and run:
```bash
gcc pth_factor.c -o pthfactor -lm
./pthfactor
```

### 2. top_articles.cpp
Compile and run:
```bash
g++ -std=c++11 -I/opt/homebrew/include -o top_articles top_articles.cpp -lcurl
./top_articles
```

### 3. top_students.sql
Import into MySQL:
```bash
mysql -u username -p database_name < top_students.sql
```
