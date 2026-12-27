# Gestion bancaire en C

Application console de gestion de comptes bancaires, développée en C avec Code::Blocks. Les données sont enregistrées dans des fichiers texte, ce qui permet de les retrouver à chaque exécution.

## Fonctionnalités

- Ajouter un compte bancaire
- Afficher tous les comptes
- Rechercher un compte
- Consulter un solde
- Effectuer un dépôt, un retrait ou un transfert
- Afficher l’historique des transactions
- Afficher le nombre de comptes et les 3 plus grands soldes

## Utilisation

1. Lancez le programme.
2. Tapez le numéro d’une option du menu.
3. Suivez les instructions à l’écran.
4. Tapez `0` pour quitter.

Le nom, le prénom, le téléphone et la date se saisissent sans espaces. Les décimales s’écrivent avec un point (ex. `150.50`).

## Fichiers de données

- `client.txt` : les clients, leurs comptes et leurs soldes
- `transaction.txt` : l’historique des dépôts, retraits et transferts

Ces fichiers sont créés automatiquement.

## Notions utilisées

Structures, fichiers, pointeurs, allocation dynamique, récursivité et tri.
