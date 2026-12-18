# Manual test cases

| ID | Action | Expected result |
|---|---|---|
| ARD-01 | Start simulation | 0 occupants; green ON, red OFF |
| ARD-02 | Press entry once | Count increases by exactly one |
| ARD-03 | Press exit after entry | Count decreases by exactly one |
| ARD-04 | Enter until capacity | Red ON, green OFF at 10/10 |
| ARD-05 | Press entry while full | No count change; rejection logged |
| ARD-06 | Exit until empty | Green ON, red OFF at 0/10 |
| ARD-07 | Press exit while empty | No count change; rejection logged |
| ARD-08 | Press/hold button | No repeated increments from one hold |
| ARD-09 | Observe display during presses | LCD refresh does not block polling |
