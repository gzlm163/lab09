#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

int getDayOfWeek(int year, int month, int day) {
  if (month < 3) {
    month += 12;
    --year;
  }
  
  int century;
  int dayOfWeek;
  
  year %= 100;
  century = year / 100;
  dayOfWeek = (day + 13 * (month + 1) / 5 + year + year / 4 + century / 4 + 5 * century) % 7;
  
  return (dayOfWeek - 2 + 7) % 7;
}

bool isLeapYear(int year) {
  return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int getDaysInMonth(int month, int year) {
  if (month == 2) {
    if (isLeapYear(year)) {
      return 29;
    } else {
      return 28;
    }
  }
  
  int daysInMonthArray[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  
  return daysInMonthArray[month - 1];
}

void printYearCalendar(int year) {
  string monthNames[] = {"january", "february", "march", "april", "may", "june", "july", "august", "september", "october", "november", "december"};
  int allDays[12];
  int allStartDays[12];
  
  for (int month = 1; month <= 12; ++month) {
    allDays[month - 1] = getDaysInMonth(month, year);
    allStartDays[month - 1] = getDayOfWeek(year, month, 1);
  }

  cout << endl;

  for (int rowIndex = 0; rowIndex < 3; ++rowIndex) {
    for (int columnIndex = 0; columnIndex < 4; ++columnIndex) {
      int month; 
      int titleLength;
      int padding;
      string title;
      
      month = rowIndex * 4 + columnIndex + 1;
      title = monthNames[month - 1];
      titleLength = title.length();
      padding = (28 - titleLength) / 2;
      
      cout << string(padding, '-') << title << string(28 - padding - titleLength, '-');
      
      if (columnIndex < 3) {
        cout << "    ";
      }
    }
    
    cout << endl;

    for (int columnIndex = 0; columnIndex < 4; ++columnIndex) {
      cout << " mon tue wed thu fri sat sun";
      
      if (columnIndex < 3) {
        cout << "    ";
      }
    }
    
    cout << endl;

    for (int week = 0; week < 6; ++week) {
      for (int columnIndex = 0; columnIndex < 4; ++columnIndex) {
        int month;
        int currentDay;
        
        month = rowIndex * 4 + columnIndex + 1;
        currentDay = week * 7 - allStartDays[month - 1] + 1;
               
        for (int dayOfWeek = 0; dayOfWeek < 7; ++dayOfWeek) {
          int dayNumber;
          
          dayNumber = currentDay + dayOfWeek;
          
          if (dayNumber < 1 || dayNumber > allDays[month - 1]) {
            cout << "    ";
          } else {
            cout << setw(4) << dayNumber;
          }
        }
        
        if (columnIndex < 3) {
          cout << "    ";
        }
      }
      
      cout << endl;
      
    }
    
    cout << endl;
    
  }
}

int main() {
  int inputYear;
  
  cout << "Enter year: ";
  cin >> inputYear;
  
  printYearCalendar(inputYear);
  
  return 0;
}
