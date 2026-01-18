addi $sp, $sp, -4
sw $s0, 0($sp)
addi $t0, $zero, 0x3000
lw $s0, 0($t0)
lw $s0, 0($sp)
addi $sp, $sp, 4
