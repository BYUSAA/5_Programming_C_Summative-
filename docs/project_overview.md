# Programming C Summative — Project Overview

**Assessment structure:** five technical projects worth 5 points each, plus a 5-point individual presentation/recording criterion (30 points total).  
**Repository:** https://github.com/BYUSAA/5_Programming_C_Summative-

## Projects

| Project | Main learning outcomes | Current implementation environment |
|---|---|---|
| 1. Smart Occupancy Monitoring | Arduino I/O, LCD/LED status, input debouncing, structures, pointers and dynamic allocation | Arduino Uno and Wokwi circuit |
| 2. Linux System Health Manager | Bash functions, system/resource monitoring, thresholds, safe process management, logging and reports | Ubuntu Linux / Ubuntu on WSL 2 |
| 3. Student Academic Records | Structures, pointers, nested dynamic arrays, CRUD, manual search/sort, weighted analytics and persistence | C11 / GCC on Ubuntu or WSL |
| 4. Sales Transaction Processing | Structures, function-pointer dispatch, callback predicates/comparators, dynamic memory, manual algorithms and file persistence | C11 / GCC on Ubuntu or WSL |
| 5. Multi-threaded Document Analyzer | File processing, case-insensitive search, per-file reports, pthread creation/join and error handling | C11 / GCC with POSIX threads on Ubuntu or WSL |

## Project 1 simulator discrepancy

The assignment brief explicitly names **Tinkercad**. The current repository circuit and public link use **Wokwi**. The two platforms must not be described as the same tool. Confirm acceptance with the lecturer or prepare and test a Tinkercad version if that is mandatory.

## Shared implementation principles

- Projects are separated into independent folders and can be built or run individually.
- C modules use headers for public interfaces and focused source files for implementation.
- Project 2 uses a menu controller and reusable shell libraries.
- Sample student, course, transaction and document fixtures are fictional.
- Runtime databases, logs, reports and build products are kept separate from committed examples.
- Input validation happens before persistent state is mutated.
- Tests use temporary files/directories where appropriate to avoid overwriting committed sample data.

## Assessment evidence boundaries

An Arduino compile and Wokwi JSON validation do not prove that a live simulator was operated. GitHub Actions output is generated on a GitHub runner, not the student's Surface. Manual screenshots should be reviewed against the feature they are said to demonstrate. The individual 10–15-minute presentation must be the student's own demonstration and explanation.

[Open the demonstration video on Google Drive](https://drive.google.com/file/d/13HfRihd5TjCjEtqNhEDqPy9FBpjIwoXF/view?usp=sharing)
