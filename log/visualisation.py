import matplotlib.pyplot as plt
import numpy as np
from matplotlib.animation import FuncAnimation
import os

#Taille de la fenetre
#nombres de planete
#Pour chaque planete
#Position
#rayon
#rayonAttraction
#posJoueur

if os.path.exists("log/log.txt"):
    fichier = open("log/log.txt", 'rt')
else:
    raise FileNotFoundError("Aucune partie détéctée. Veuillez faire une simulation avant de lancer la visualisation.")
ligneList = fichier.readlines()
fichier.close()

###Extraction
winS = ligneList[0][:-1].split(';')
nbPlanete = int(ligneList[1][:-1])
posPlanete = ligneList[2][:-2].split(';')
posPlanete = np.array([list(map(float, pos.split(','))) for pos in posPlanete])
rayPlanete = ligneList[3][:-2].split(';')
rayAtraPlanete = ligneList[4][:-2].split(';')

temp = ligneList[5][:-1].split(';')
posJoueur = np.empty([0,2])
posVit = np.empty([0,2])
posAcc = np.empty([0,2])
# for i in temp:
#     i = i.split('|')
#     posJoueur = np.append(posJoueur, [list(map(float,i[0].split(',')))], axis=0)
#     posVit = np.append(posVit, [list(map(float,i[1].split(',')))], axis=0)
#     posAcc = np.append(posAcc, [list(map(float,i[2].split(',')))], axis=0)
posJoueur_list = []
posVit_list = []
posAcc_list = []

for i in temp:
    i = i.split('|')
    posJoueur_list.append(list(map(float, i[0].split(','))))
    posVit_list.append(list(map(float, i[1].split(','))))
    posAcc_list.append(list(map(float, i[2].split(','))))

posJoueur = np.array(posJoueur_list)
posVit = np.array(posVit_list)
posAcc = np.array(posAcc_list)

###Affichage
pgcd = np.gcd(int(winS[0]), int(winS[1]))
a = int(winS[0])/pgcd
b = int(winS[1])/pgcd
fig = plt.figure(figsize=(a,b))
plt.plot([0,int(winS[0]),int(winS[0]),0,0],[0,0,int(winS[1]),int(winS[1]),0])

for i in range(nbPlanete):
    circle = plt.Circle((posPlanete[i][0], posPlanete[i][1]), float(rayPlanete[i]), color='r')
    plt.gca().add_patch(circle)
    circle = plt.Circle((posPlanete[i][0], posPlanete[i][1]), float(rayAtraPlanete[i]), color='b', fill=False)
    plt.gca().add_patch(circle)

#Tout afficher en même temps
# point = plt.scatter(posJoueur[:,0],posJoueur[:,1])
# print(posAcc[:,0])
# vit = plt.quiver(posJoueur[:,0],posJoueur[:,1],posVit[:,0],posVit[:,1], 0.1, clim = [0,1])
# acc = plt.quiver(posJoueur[:,0],posJoueur[:,1],posAcc[:,0],posAcc[:,1], np.sqrt(posAcc[:,0]**2*posAcc[:,1]**2), clim = [0,0.01])

#point = plt.scatter(posJoueur[0][0],posJoueur[0][1])
circle = plt.Circle((posJoueur[0][0],posJoueur[0][1]), 20, color='g') #Changer le rayon avec la valeur du rayon du joueur
joueur = plt.gca().add_patch(circle)
vit = plt.quiver(posJoueur[0][0],posJoueur[0][1],posVit[0][0],posVit[0][1])
acc = plt.quiver(posJoueur[0][0],posJoueur[0][1],posAcc[0][0]+0.05,posAcc[0][1])


# x = np.linspace(0, float(winS[0]), 400)
# y = -1.29132*x + 99.601
# mask = (y >= 0) & (y <= float(winS[1]))
# plt.plot(x[mask], y[mask], label='droite des points', color='g')

# Afficher les deux points spécifiés
# plt.scatter([45.208,45.1601], [41.2229,41.1352], color='purple', label='Point de contact')
# plt.legend()


# Changed from i = 0 to i = 0 and added better handling for animation
i = 0
def animate(frame):
    global posJoueur, posVit, posAcc, i
    
    # Check if i is within bounds before accessing the array
    if i < len(posJoueur):
        circle.set_center((posJoueur[i][0], posJoueur[i][1]))
        #joueur.set_offsets((posJoueur[i][0], posJoueur[i][1]))
        vit.set_offsets((posJoueur[i][0], posJoueur[i][1]))
        vit.set_UVC(posVit[i][0], posVit[i][1])
        acc.set_offsets((posJoueur[i][0], posJoueur[i][1]))
        acc.set_UVC(posAcc[i][0], posAcc[i][1])
        
        # Only increment if we have more than one position
        if len(posJoueur) > 1 and i < len(posJoueur)-1:
            i += 1
        # Don't cycle if there's only one data point
        elif len(posJoueur) > 1:
            plt.pause(1)
            i = 0
    else:
        i = 0  # Reset if index is out of bounds
    
    return circle, vit, acc  # Return artists that were modified
    
# Only create animation if there's enough data to animate
if len(posJoueur) > 1:
    anim = FuncAnimation(fig, animate, interval=1, blit=True, frames=len(posJoueur), repeat=True)
else:
    print("Animation désactivée: seulement une position disponible.")

plt.show()