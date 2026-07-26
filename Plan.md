Your overall design is good. Keeping **Fetch → Decode → Execute** separate is a perfectly valid architecture (it's how many real CPUs are described), even though many emulators combine decode and execute for simplicity.

I would make one small change:

* `fetch()` → only fetches the opcode.
* `decode()` → figures out **what instruction** and **what addressing mode** it is.
* `execute()` → performs the instruction.

This means `decode()` should **not** execute anything.

---

# Step 1: What to implement first?

Don't implement opcodes in hexadecimal order.

Implement them in this order:

### Stage 1 (Very Easy)

```
LDA
LDX
LDY

STA
STX
STY

TAX
TAY
TXA
TYA
TSX
TXS

INX
DEX
INY
DEY

NOP
```

These let you verify:

* Registers
* Memory
* Flags
* PC incrementing

---

### Stage 2

```
JMP
JSR
RTS
```

Now programs can actually jump around.

---

### Stage 3

```
CMP
CPX
CPY

ADC
SBC
```

---

### Stage 4

```
AND
ORA
EOR
BIT
```

---

### Stage 5

```
ASL
LSR
ROL
ROR

INC
DEC
```

---

### Stage 6

```
Branches
```

```
BEQ
BNE
BCC
BCS
BMI
BPL
BVC
BVS
```

---

### Stage 7

```
PHA
PLA
PHP
PLP
```

---

### Stage 8

```
BRK
RTI
```

---

# Step 2: What should decode() do?

Think of decode as translating

```
A9
```

into

```
Instruction = LDA

Address Mode = Immediate
```

For example

```
Opcode : A9

↓

Instruction : LDA

↓

Mode : Immediate

↓

Bytes : 2

↓

Cycles : 2
```

Your CPU should remember this information for execute().

For example, conceptually your CPU could store:

```
Current Instruction

Current Address Mode

Current Cycle Count
```

These become member variables.

---

# Step 3: execute()

Instead of switching on the opcode again, execute should switch on the decoded instruction.

Conceptually:

```
execute()

↓

switch(currentInstruction)

↓

LDA

↓

ADC

↓

STA

↓

JMP
```

Notice something nice:

```
LDA Immediate
LDA ZeroPage
LDA Absolute
```

all become

```
execute LDA
```

The addressing mode already tells execute where the operand comes from.

---

# Step 4: run()

A run loop is simply

```
while(cpu_running)
{
    fetch();

    decode();

    execute();
}
```

Nothing more.

---

# Step 5: A better decode

Instead of

```
A9
```

meaning nothing,

decode converts it into

```
Instruction = LDA

Mode = Immediate
```

Another opcode

```
AD
```

becomes

```
Instruction = LDA

Mode = Absolute
```

Notice both become the **same instruction**.

Only the addressing mode changes.

---

# Step 6: How execute() thinks

Suppose execute receives

```
Instruction = LDA

Mode = Absolute
```

The execution flow is

```
Read operand according to mode

↓

Load into A

↓

Update Z

↓

Update N
```

Now another opcode

```
A5
```

decodes into

```
Instruction = LDA

Mode = ZeroPage
```

Execute does

```
Read operand according to mode

↓

Load into A

↓

Update flags
```

The actual LDA logic is identical. Only the operand-fetching differs.

---

# Step 7: I'd add two enums

Instead of decoding directly to raw opcodes, define two enums:

```
Instruction

LDA
STA
ADC
JMP
NOP
...
```

and

```
AddressMode

Immediate
ZeroPage
Absolute
AbsoluteX
IndirectY
...
```

Now `decode()` fills in:

```
currentInstruction = LDA

currentMode = Immediate
```

This is much cleaner than having `execute()` deal with 151 different opcode values.

---

# Recommended member variables

Your class is missing a few fields that make this design much cleaner:

```text
Current opcode

Current instruction

Current addressing mode

Operand address (effective address)

Fetched operand value

Remaining cycles (optional if you later emulate timing)
```

---

## Overall architecture

```text
run()

    |
    v

fetch()

    |
    v

opcode = A9

    |
    v

decode()

    |
    +--> instruction = LDA
    |
    +--> addressing mode = Immediate

    |
    v

execute()

    |
    +--> Read operand (Immediate)
    |
    +--> A = operand
    |
    +--> Update Zero flag
    |
    +--> Update Negative flag

    |
    v

Next instruction
```

I think this architecture is an excellent choice for a first emulator because it's easy to debug: you can inspect the decoded instruction and addressing mode before anything modifies the CPU state. Once it's working, you can later optimize it (for example, by using a 256-entry opcode table) without changing the overall behavior.
