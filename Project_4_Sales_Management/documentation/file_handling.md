# File handling

Runtime text records have the form `T|id|product|quantity|unit_price|total|YYYY-MM-DD`. Loading occurs into a temporary database; duplicate IDs, malformed rows and inconsistent totals are rejected. The existing database is replaced only after a successful complete load.
