1.Basic Booting:
Done

2. GDT(Global Description Table):
   Table of segment descriptors.
   Each has:
   - Base address of the segment
   - Limit (size of the segment)
   - Access permissions (read/write/execute)
   - Privilege level (Ring 0–3)
   - Type (code, data, system, etc.)

   we will set these
   Base as 0
   Limit as 0xfffff (max)
   Privilege 00 is the max Privilege
   Type -> 1 for Code or data

   next step:
   .h file to define the struct GDT
   .c file with init file to initiate values
   .asm file to link .c and run that in .asm
