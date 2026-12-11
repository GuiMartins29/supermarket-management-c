# 🛒 Supermarket Management System in C

Console application for managing a supermarket's **products**, **sales** and **billing**, written in C as the final project of the *Programming (PC)* course at ISEC – Polytechnic of Coimbra (2026).

Everything is kept in **dynamic linked lists** while the program runs and saved to **binary files**, so the data survives between sessions.

## ✨ Features

**📦 Product management**
- Add, list, update the price of, and remove products (code, name, brand, type, retail price)
- Manage **product types** (create, rename, delete): renaming a type updates every product that uses it, and a type in use cannot be deleted
- Create a new type halfway through adding a product, without losing what you already typed
- List all products or filter them by type

**🧾 Sales**
- Register sales with several items each; the current date is detected automatically and can be changed
- List sales, open the details and **edit the items of an existing sale**, with totals recalculated automatically

**📊 Statistics and billing**
- Totals: number of products, number of sales, total revenue
- Billing reports for all products or for a single product, with an optional **date-range filter**

**🛡️ Robust input**
- Safe reading of integers, decimals and text (`fgets` + `sscanf`): invalid input never crashes the program
- Prices accept both `0.89` and `0,89`
- Duplicate codes, invalid indexes and empty lists are all handled

## 🧠 How it works

```
            main.c ── main menu loop
              │
   ┌──────────┼──────────────┬──────────────┐
   ▼          ▼              ▼              ▼
Produtos.c  Vendas.c     Relatorios.c    Utils.c
(products   (sales and   (statistics     (menus, safe
 and types)  items)       and billing)    input, screen)
   │          │
   ▼          ▼
produtos.dat  vendas.dat · itens.dat      ← binary files
tipos_produtos.txt                        ← text file
```

Data model (`Estruturas.h`) — three singly linked lists:

| Struct | Fields |
|---|---|
| `Produto` | code, name, brand, type, retail price |
| `Venda` | sale code, date, total price, number of items |
| `ItemVenda` | sale code, product code, quantity, line total |

`ItemVenda` links each sale to its products through their codes, like a junction table in a database.

## 🚀 Build and run

Requires a C compiler (`gcc` or `clang`). Works on **macOS, Linux and Windows**.

```bash
make            # compile
./supermercado  # run
```

Or without `make`:

```bash
gcc -Wall -std=c11 -o supermercado src/*.c
./supermercado
```

The data files are created in the folder where you run the program.

## 🖥️ Example

```
--- LISTA DE TODOS OS PRODUTOS ---
Codigo   | Nome                 | Marca           | Tipo            | PVP
--------------------------------------------------------------------------------
101      | Leite meio-gordo     | Mimosa          | Mercearia       | 0.89 euros
```

*(The interface is in Portuguese.)*

## 📁 Structure

```
src/
├── Main.c          Main menu and program loop
├── Estruturas.h    Data structures (linked-list nodes)
├── Produtos.c/.h   Products and product types
├── Vendas.c/.h     Sales and sale items
├── Relatorios.c/.h Statistics and billing reports
└── Utils.c/.h      Menus, safe input, screen helpers
```

## 👤 Author

Guilherme Martins — BSc in Electrical and Computer Engineering, ISEC
