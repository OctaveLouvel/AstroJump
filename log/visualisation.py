import matplotlib.pyplot as plt
import numpy as np
from matplotlib.animation import FuncAnimation

#Taille de la fenetre
#nombres de planete
#Pour chaque planete
#Position
#rayon
#rayonAttraction
#posJoueur

fichier = open("log/log.txt",'rt')
ligneList = fichier.readlines()
fichier.close()

#Extraction
winS = ligneList[0][:-1].split(';')
nbPlanete = int(ligneList[1][:-1])
posPlanete = ligneList[2][:-2].split(';')
posPlanete = np.array([list(map(float, pos.split(','))) for pos in posPlanete])
rayPlanete = ligneList[3][:-2].split(';')
rayAtraPlanete = ligneList[4][:-2].split(';')
posJoueur = ligneList[5][:-1].split(';')
posJoueur = np.array([list(map(float, pos.split(','))) for pos in posJoueur])

# Filtrer les positions des joueurs pour ne garder que celles dans les limites de la fenêtre
posJoueur = posJoueur[(posJoueur[:, 0] >= 0) & (posJoueur[:, 0] <= float(winS[0])) & 
                      (posJoueur[:, 1] >= 0) & (posJoueur[:, 1] <= float(winS[1]))]

#Affichage
fig = plt.figure(figsize=(16, 9))
plt.plot([0,int(winS[0]),int(winS[0]),0,0],[0,0,int(winS[1]),int(winS[1]),0])
for i in range(nbPlanete):
    circle = plt.Circle((posPlanete[i][0], posPlanete[i][1]), float(rayPlanete[i]), color='r')
    plt.gca().add_patch(circle)
    circle = plt.Circle((posPlanete[i][0], posPlanete[i][1]), float(rayAtraPlanete[i]), color='b', fill=False)
    plt.gca().add_patch(circle)
# for i, (x, y) in enumerate(posJoueur):
#     plt.text(x, y, str(i+1), fontsize=12, ha='right')
plt.scatter(posJoueur[:,0],posJoueur[:,1])

# def animate(self):
    
#     return
# anim = FuncAnimation(fig, animate, interval=2, blit=False,frames=500)

plt.show()