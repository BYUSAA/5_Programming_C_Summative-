# Academic calculations

## Course percentage

For one course:

`course_percentage = 100 * marks_obtained / maximum_marks`

The maximum must be greater than zero, and marks must be finite and between zero and maximum inclusive.

## Student weighted average

The overall average is weighted by course maximum marks:

`student_average = 100 * sum(course marks) / sum(course maximum marks)`

A student with no courses has an undefined average and is displayed as N/A. Such students are excluded from pass/fail and highest/lowest student-average calculations.

## Pass and fail

A student whose weighted average is at least 50% is counted as passing; below 50% is failing. Exactly 50% is a pass.

## Cohort analytics

The report includes:
- Number of registered students.
- Total registered courses.
- Overall weighted average across every registered course result.
- Number of students passing and failing.
- Highest and lowest student weighted average.
- Weighted average performance per course code.
- Number of students in each programme.

Course averages are grouped by course code and use the combined marks and maximum marks for all students taking that course.
