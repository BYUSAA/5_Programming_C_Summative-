# Testing guide

Run `make clean all test`. The integration test drives the menu with known input, checks registration/course/report output, verifies the saved file, starts a second process to prove reload persistence, and checks duplicate-ID rejection. Supplement with manual tests for update/delete, every search/sort mode, allocation failure and unreadable/unwritable files.
