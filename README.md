# group 10 – vending machine project (EE2010)

hello Mr Cheong! this is our group project for EE2010 software engineering. it's a vending machine written in c++ that lets you pick snacks, checks your allergies and dietary stuff, and lets you pay with card, cash or apple pay.

## what it does

- shows a menu of products with prices and how many are left
- warns you if a product has something you're allergic to
- warns you if a product doesn't match your diet (vegan, vegetarian etc)
- lets you pay by card, cash (gives you change) or apple pay
- takes the item out of stock once you've paid
- admin can add/remove/update products, maintenance can restock

## the classes

| class | what it's for |
| --- | --- |
| `Date` | stores expiry dates and checks they're real dates |
| `Product` | one snack, with its price, allergens, tags and stock |
| `Inventory` | the list of all products in the machine |
| `VendingMachine` | runs a purchase: select, pay, dispense |
| `Payment` | abstract base class for all payments |
| `CardPayment` / `CashPayment` / `ApplePayPayment` | the three ways to pay |
| `AllergenChecker` | compares a product's allergens with yours |
| `DietaryFilter` | checks if a product fits your diet |
| `Admin` | adds, removes and updates products |
| `Maintenance` | restocks products and checks if anything's run out |

## folder layout

```
source/     all the .h and .cpp files, plus main.cpp as required by the specification
docs/       class diagram, SRS, test plan
```

## how to run it

1. open the project in clion
2. press the hammer
3. hit run (the green play button)

by default it runs all the unit tests. if everything's fine you'll see a bunch of "tests passed" lines.
the demo code has been commented 

##  instrutions for running the demo (extra information)

the demo is commented out in main.cpp (the spec says to). to try it:

1. find the /* COMMENTING OUT THE DEMO STARTS HERE line and the DEMO ENDS HERE */ line and delete them
2. in main(), uncomment runDemo();
3. run it and follow the menu – type numbers to pick stuff, 0 to quit

##  the team

- specification engineer – Inas
- design engineer – rohit
- implementation engineer – Antoniya
- implementation engineer – Timothy
- test engineer –  Kaelin (with help from Antoniya, Inas, and Antniya)

