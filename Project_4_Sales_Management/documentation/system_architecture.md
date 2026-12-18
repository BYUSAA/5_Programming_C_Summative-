# System architecture

The menu layer routes user operations to transaction management, function-pointer operation dispatch, callback-based filtering/counting, manual search/sort, analytics and file persistence modules. `SalesDatabase` owns a dynamically grown array of `Transaction` records.
