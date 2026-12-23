# Student and course CRUD operations

## Student operations

- **Create:** Read ID, names, programme and year. Validate positive unique ID, bounded text and year range before appending.
- **Read:** Display all students or locate one student by ID, including course results and weighted average.
- **Update:** Locate the existing record first. Read and validate the replacement fields before applying them, so invalid year input causes no partial update.
- **Delete:** Locate the student, free the nested course array, shift later records down, shrink the array where possible and report a missing ID without changing the data.

## Course operations

- Add a course to an existing student after validating code, name, marks and maximum marks.
- Reject a duplicate course code within the same student's list.
- Update marks only after the student and course are found and the new marks are valid.
- Display each course's percentage and PASS/FAIL classification.

Course removal is not a separate menu operation in this assignment's required feature list. Removing a student frees all of that student's courses.
