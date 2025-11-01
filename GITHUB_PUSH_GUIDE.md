# 🚀 Guide de Publication sur GitHub

Votre projet Mini-Shell est maintenant prêt pour GitHub ! Voici les étapes pour le publier :

## Étape 1 : Créer un nouveau repository sur GitHub

1. Allez sur [github.com/new](https://github.com/new)
2. **Repository name** : `Mini-Shell`
3. **Description** : `A lightweight shell implementation written in C with command parsing and execution capabilities.`
4. **Visibility** : `Public`
5. **Initialize** : `Do not initialize` (vous avez déjà un .git)
6. Cliquez sur **Create repository**

## Étape 2 : Connecter votre repository local à GitHub

```bash
cd /home/fret/Bureau/1A/2\ SEM/c/Mini-shell

# Vérifier le remote existant
git remote -v

# Si aucun remote n'existe, l'ajouter :
git remote add origin https://github.com/Alex-Amedro/Mini-Shell.git

# Ou si un remote existe avec un vieux URL, le mettre à jour :
git remote set-url origin https://github.com/Alex-Amedro/Mini-Shell.git
```

## Étape 3 : Ajouter et committer les changements

```bash
# Ajouter tous les fichiers
git add -A

# Vérifier les changements
git status

# Faire un commit
git commit -m "chore: clean up project structure and add documentation

- Remove temporary files and organize into src/, include/, docs/
- Add comprehensive README with features and usage
- Add detailed PORTFOLIO.md for portfolio visibility
- Add MIT LICENSE
- Add CONTRIBUTING.md guidelines
- Add .gitignore for C projects"
```

## Étape 4 : Renommer la branche (si nécessaire)

```bash
# Si vous êtes sur 'master', renommer en 'main'
git branch -M main
```

## Étape 5 : Pusher vers GitHub

```bash
# Premier push avec -u pour tracker la branche
git push -u origin main

# Ou si vous avez déjà configuré le tracking :
git push
```

## Étape 6 : Vérifier sur GitHub

1. Allez sur `https://github.com/Alex-Amedro/Mini-Shell`
2. Vérifiez que :
   - ✅ Le README.md s'affiche bien
   - ✅ La structure des fichiers est visible
   - ✅ Le LICENSE apparaît
   - ✅ Le PORTFOLIO.md est accessible

## Fichiers Créés / Modifiés

✅ **README.md** - Documentation principale du projet  
✅ **PORTFOLIO.md** - Page portfolio détaillée  
✅ **LICENSE** - Licence MIT  
✅ **CONTRIBUTING.md** - Guide de contribution  
✅ **.gitignore** - Fichiers à ignorer pour C  
✅ **Structure nettoyée** :
  - `src/` - Fichiers source (.c)
  - `include/` - En-têtes (.h)
  - `docs/` - Documentation et matériaux de cours

## ⚠️ Importante Note

Changez `Alex-Amedro` dans les URLs par votre véritable nom d'utilisateur GitHub si différent !

## Commandes Utiles

```bash
# Voir l'historique des commits
git log --oneline

# Voir les changements non commitées
git status

# Voir les changements détaillés
git diff

# Vérifier les remotes
git remote -v

# Mettre à jour après des changements locaux
git add -A
git commit -m "Your message"
git push
```

## Après la publication

1. **Badge de README** : Ajoutez un badge dans le README.md si désiré
2. **Topics** : Ajoutez des topics sur GitHub (shell, C, POSIX, etc.)
3. **Releases** : Créez une première release (v1.0)
4. **Discussions** : Activez les discussions si souhaité

---

**Bon courage avec votre publication GitHub ! 🎉**
