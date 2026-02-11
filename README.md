# Tamper-Safe Ledger

This is a personal project I built to understand the **tamper-proof mechanisms** behind blockchains.

## Core Concepts

The ledger relies on two key attributes:

- **`hash`**  
  A value computed using:  
  `SHA256(index + prevHash + data + timestamp)`

- **`prevHash`**  
  Stores the hash of the previous block in the chain

Together, these ensure that neither the data nor the hash can be altered without detection.  
Any tampering results in a changed hash value, immediately exposing the modification.

## Running the Program

```bash
git clone <repo-url>
```

##C Program:

```bash
gcc -o ledger tampersafe_ledger.c -lssl -lcrypto
./ledger
```
##Java Program:

```bash
javac TamperSafeLedger.java
java TamperSafeLedger
```
