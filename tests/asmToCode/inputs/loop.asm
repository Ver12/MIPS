addi $t0, $zero, 0
addi $t1, $zero, 5
addi $t2, $zero, 0x3000
lw $t3, 0($t2)
add $t0, $t0, $t3
addi $t2, $t2, 4
addi $t1, $t1, -1
beq $t1, $zero, 1
j 3
nop
