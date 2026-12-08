# CPlusPlus-Application-Design
My C++ Application Design class projects and assignments.

# Student Record Management System — Modules 8 and 9

## Module 8: Input Validation
I added input validation to my student record management program. The program checks that student IDs are positive whole numbers and are not duplicates. Student names cannot be empty or just spaces. Grades must be numbers from 0 to 100. The menus reject invalid choices, and numeric inputs reject letters or extra characters. When the user enters invalid information, the program displays an error message and lets them try again instead of ending the operation.

## Module 9: AI-Powered Feature (Mock Prototype)
**Feature:** Student Performance Advisor.

**What it does:** The advisor reviews a student's grade and provides a study recommendation. This is a rule-based mock prototype, not a live AI model.

**Data needed:** Student ID, student name, and grade from the existing student records.

**What the user sees:** The user chooses the advisor from the Admin or Regular User menu, enters a student ID, and sees the student's information and a recommendation. A grade of 90 or higher gets encouragement, 70–89 gets a review suggestion, and below 70 gets a tutoring and study-plan suggestion.

**Where AI fits into the application:** The advisor is a separate function that uses the existing binary search to retrieve a student. In a future version, the rule-based recommendation could be replaced by a real AI service that receives student performance data and returns personalized advice. The existing classes, record storage, and menus could stay the same.

## Files
- `Module08_Data/main.cpp` — student record system with input validation.
- `Module09_AI/main.cpp` — validated student record system with a mock AI advisor.

## Module 12: C++ and AI Performance

For Module 12, I researched TensorFlow, an AI framework that uses C++ for computational operations and running machine-learning models. C++ helps with performance because it can efficiently handle calculations and memory.

For my Student Record Management System, I added a performance report that calculates the average grade and counts passing and failing students. The function uses one loop to process the student records instead of repeatedly going through the array.

If my application expanded to thousands of students, C++ would be useful for processing records efficiently, performing calculations, and supporting AI-powered student performance analysis.

**Source:** https://www.tensorflow.org/api_docs/

Modules 11 and 13: Inventory Management System
This C++ application helps small businesses manage product IDs, names, quantities and prices. Users can add, view, search, update and delete products, and generate an inventory report. Records are saved to inventory.txt and loaded on startup.
Course topics used
- Modules 2–4: data types, strings, menu control flow, functions and arrays.
- Modules 5–6: functions, pointers and classes.
- Module 7: sorted records and binary search by ID.
- Module 8: input validation for IDs, names, quantities, prices and menu options. Invalid entries display an error and allow a retry.
- Module 12: a single-pass inventory report calculates total value and counts low-stock products in O(n) time.
- File I/O: ifstream and ofstream preserve records between runs.

## Module 10 – Future of My Application

### Future of My Inventory Management System

Five years from now, I envision my Inventory Management System becoming more advanced through the integration of artificial intelligence. AI could help automate repetitive tasks, improve efficiency, and reduce human errors.

### Three Tasks AI Could Automate

1. **Inventory Tracking:** AI could automatically monitor inventory levels and notify users when products are running low.

2. **Demand Prediction:** AI could analyze previous sales and inventory records to predict which products will be needed in the future.

3. **Error Detection:** AI could identify duplicate records, incorrect quantities, and other inconsistencies within the inventory system.

### Two Tasks Human Developers Should Remain Responsible For

1. **Security and Data Privacy:** Human developers should remain responsible for protecting sensitive information, managing user permissions, and ensuring that the application is secure.

2. **Application Design and Decision-Making:** Human developers should determine how the application functions, implement new features, and make final decisions regarding changes to the system.

### Conclusion

Integrating AI into my Inventory Management System could make the application more efficient, accurate, and easier to use. However, human developers should remain responsible for important decisions involving security, functionality, and reliability. Combining AI automation with human oversight would help create a more dependable application.