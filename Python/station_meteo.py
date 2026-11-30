import numpy as np
import matplotlib.pyplot as plt
import control

from regulation import (creer_procede, creer_correcteur, boucle_fermee,
                        performances_theoriques, afficher_tableau)

# 1. Procédé G(s) = 1 / (1 + 4s)
G = creer_procede(K=1, T=4)

# 2. Correcteurs du tableau
parametres = {
    "P":   dict(Kp=2),
    "PI":  dict(Kp=2, Ki=0.5),
    "PID": dict(Kp=2, Ki=0.5, Kd=0.4),
}
correcteurs = {nom: creer_correcteur(**p) for nom, p in parametres.items()}

# 3. Fonctions de transfert en boucle fermée
bf = {nom: boucle_fermee(G, C) for nom, C in correcteurs.items()}
for nom, T in bf.items():
    print(f"\nBoucle fermée ({nom}) :{T}")

# 4. Réponses indicielles sur 0 à 30 s (même vecteur temps)
t = np.linspace(0, 30, 3001)
reponses = {}
for nom, T in bf.items():
    _, y = control.step_response(T, T=t)
    reponses[nom] = y

# 5. Tracé
plt.figure(figsize=(9, 5))
for nom, y in reponses.items():
    plt.plot(t, y, label=nom)
plt.plot(t, np.ones_like(t), "k--", label="Consigne")
plt.xlabel("Temps (s)")
plt.ylabel("Sortie y(t)")
plt.title("Réponses indicielles en boucle fermée : P, PI, PID")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.savefig("reponses_pid.png", dpi=150)
plt.show()

# 6. Performances
resultats = {nom: performances_theoriques(bf[nom], t, y)
             for nom, y in reponses.items()}
afficher_tableau(resultats)