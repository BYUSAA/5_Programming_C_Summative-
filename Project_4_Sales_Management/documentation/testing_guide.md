# Testing guide

Run `make clean all test`. The integration test drives transaction creation, function-pointer dispatch, callback filtering, file save/reload and duplicate-ID rejection using a temporary database. Supplement with manual update/delete, search/sort, no-record and invalid-price/date checks.
