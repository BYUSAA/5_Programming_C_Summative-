# Error handling

The command line requires a non-empty keyword and at least one file. Input count is capped at 256 and path/keyword copies are length-checked. Allocation failure aborts before thread creation. Missing files generate a failure result/report. Thread creation/join errors are surfaced.
