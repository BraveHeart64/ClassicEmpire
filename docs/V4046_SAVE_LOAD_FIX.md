# v4.0.46 Save/load city production fix

The city loader mistakenly rejected production IDs greater than MISSIONARY (22), even though City Walls is ID 23. This produced the “Damaged city” error for valid saves, including the provided v20 save containing San Salvador producing City Walls. The loader now accepts all valid production IDs in the ITEMS table. No save file conversion is necessary; the existing v20 save remains unchanged. Save format stays v22.

ZIP integrity checked; C++ build and runtime test not performed.
