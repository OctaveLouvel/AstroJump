import matplotlib.pyplot as plt
import numpy as np
from matplotlib.animation import FuncAnimation
import os

# Check file path - try both relative paths
log_path = "log/log.txt"
if not os.path.exists(log_path):
    log_path = "../log/log.txt"
    if not os.path.exists(log_path):
        raise FileNotFoundError("Aucune partie détéctée. Veuillez faire une simulation avant de lancer la visualisation.")

fichier = open(log_path, 'rt')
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
posJoueur_list = []
posVit_list = []
posAcc_list = []

for i in temp:
    parts = i.split('|')
    if len(parts) >= 3:
        posJoueur_list.append(list(map(float, parts[0].split(','))))
        posVit_list.append(list(map(float, parts[1].split(','))))
        posAcc_list.append(list(map(float, parts[2].split(','))))

posJoueur = np.array(posJoueur_list)
posVit = np.array(posVit_list)
posAcc = np.array(posAcc_list)

###Affichage
fig_width = 12
fig_height = fig_width * int(winS[1]) / int(winS[0])
fig = plt.figure(figsize=(fig_width, fig_height))

plt.grid(True, linestyle='--', alpha=0.7)

plt.plot([0,int(winS[0]),int(winS[0]),0,0],[0,0,int(winS[1]),int(winS[1]),0], 'k-')

plt.xlim(-100, int(winS[0])+100)
plt.ylim(-100, int(winS[1])+100)

for i in range(nbPlanete):
    planet = plt.Circle((posPlanete[i][0], posPlanete[i][1]), float(rayPlanete[i]), color='r', alpha=0.7)
    plt.gca().add_patch(planet)
    attraction = plt.Circle((posPlanete[i][0], posPlanete[i][1]), float(rayAtraPlanete[i]), color='b', fill=False, alpha=0.4)
    plt.gca().add_patch(attraction)
    plt.text(posPlanete[i][0], posPlanete[i][1], f"Planet {i+1}", ha='center', va='center', color='white')

# Pour montrer le chemin
path_line, = plt.plot([], [], 'g-', alpha=0.5, linewidth=1.5)

# Le Joueur
player_circle = plt.Circle((posJoueur[0][0], posJoueur[0][1]), 20, color='g')
plt.gca().add_patch(player_circle)

# Vecteurs pour la vitesse et l'accélération
vel_vector = plt.quiver(posJoueur[0][0], posJoueur[0][1], posVit[0][0], posVit[0][1], color='b', scale=50)
acc_vector = plt.quiver(posJoueur[0][0], posJoueur[0][1], posAcc[0][0], posAcc[0][1], color='r', scale=50)

# Ajouter du texte d'information
info_text = plt.text(10, int(winS[1])-30, "", fontsize=10)

# Ajouter un titre et des étiquettes
plt.title('Visualisation de la Simulation Physique')
plt.xlabel('Position X')
plt.ylabel('Position Y')

i = 0
trajectory_x = []
trajectory_y = []

# Add these two helper functions to handle mouse events
def on_mouse_move(event):
    """Force visibility when mouse moves over figure"""
    if not animation_paused[0]:  # Only if animation is running
        player_circle.set_visible(True)
        vel_vector.set_visible(True)
        acc_vector.set_visible(True)
        path_line.set_visible(True)
        fig.canvas.draw_idle()

def force_redraw(event):
    """Force a complete redraw on mouse click"""
    player_circle.set_visible(True)
    vel_vector.set_visible(True)
    acc_vector.set_visible(True)
    path_line.set_visible(True)
    fig.canvas.draw_idle()

def animate(frame):
    global posJoueur, posVit, posAcc, i, trajectory_x, trajectory_y
    
    # Vérifier si i est dans les limites avant d'accéder au tableau
    if i < len(posJoueur):
        # Mettre à jour la position du joueur
        player_circle.set_center((posJoueur[i][0], posJoueur[i][1]))
        player_circle.set_visible(True)  # Force visibility
        
        # Mettre à jour les vecteurs de vitesse et d'accélération
        vel_vector.set_offsets((posJoueur[i][0], posJoueur[i][1]))
        vel_vector.set_UVC(posVit[i][0], posVit[i][1])
        vel_vector.set_visible(True)  # Force visibility
        
        acc_vector.set_offsets((posJoueur[i][0], posJoueur[i][1]))
        acc_vector.set_UVC(posAcc[i][0], posAcc[i][1])
        acc_vector.set_visible(True)  # Force visibility
        
        # Mettre à jour la trajectoire
        trajectory_x.append(posJoueur[i][0])
        trajectory_y.append(posJoueur[i][1])
        path_line.set_data(trajectory_x, trajectory_y)
        
        # Mettre à jour le texte d'information
        speed = np.sqrt(posVit[i][0]**2 + posVit[i][1]**2)
        acc_mag = np.sqrt(posAcc[i][0]**2 + posAcc[i][1]**2)
        info_text.set_text(f"Frame: {i}/{len(posJoueur)}\nPos: ({posJoueur[i][0]:.1f}, {posJoueur[i][1]:.1f})\nVitesse: {speed:.2f}\nAccélération: {acc_mag:.2f}")
        
        # Avancer de plusieurs frames selon le facteur de vitesse
        i += speed_factor[0]
        
    else:
        # Réinitialiser pour la boucle
        i = 0
        trajectory_x = []
        trajectory_y = []
        path_line.set_data(trajectory_x, trajectory_y)
    
    return player_circle, vel_vector, acc_vector, path_line, info_text

def on_close(event):
    plt.close('all')

fig.canvas.mpl_connect('close_event', on_close)

# Connect the mouse event handlers
fig.canvas.mpl_connect('motion_notify_event', on_mouse_move)
fig.canvas.mpl_connect('button_press_event', force_redraw)

# Ajouter une barre d'outils pour mettre en pause/jouer
from matplotlib.widgets import Button, Slider

# Créer des axes pour les boutons
pause_ax = plt.axes([0.7, 0.01, 0.1, 0.05])
reset_ax = plt.axes([0.81, 0.01, 0.1, 0.05])
speed_ax = plt.axes([0.45, 0.01, 0.2, 0.03])  # Nouvel axe pour le contrôle de vitesse

# Créer des boutons et slider
pause_button = Button(pause_ax, 'Pause/Play')
reset_button = Button(reset_ax, 'Réinitialiser')
speed_slider = Slider(speed_ax, 'Vitesse', 1, 20, valinit=1, valstep=1)

# Animation mise en pause/jouer state
animation_paused = [False]
anim = None
speed_factor = [1]  # Facteur de vitesse (nombre de frames à sauter)

def toggle_pause(event):
    animation_paused[0] = not animation_paused[0]
    if animation_paused[0]:
        anim.event_source.stop()
    else:
        anim.event_source.start()

def reset_animation(event):
    global i, trajectory_x, trajectory_y
    i = 0
    trajectory_x = []
    trajectory_y = []
    path_line.set_data(trajectory_x, trajectory_y)
    player_circle.set_center((posJoueur[0][0], posJoueur[0][1]))
    vel_vector.set_offsets((posJoueur[0][0], posJoueur[0][1]))
    vel_vector.set_UVC(posVit[0][0], posVit[0][1])
    acc_vector.set_offsets((posJoueur[0][0], posJoueur[0][1]))
    acc_vector.set_UVC(posAcc[0][0], posAcc[0][1])
    info_text.set_text("")
    speed_slider.set_val(1)  # Réinitialiser la vitesse
    fig.canvas.draw_idle()

def update_speed(val):
    speed_factor[0] = int(val)

pause_button.on_clicked(toggle_pause)
reset_button.on_clicked(reset_animation)
speed_slider.on_changed(update_speed)

# Seulement créer l'animation s'il y a suffisamment de données pour animer
if len(posJoueur) > 1:
    anim = FuncAnimation(fig, animate, interval=40, blit=False,  # Interval ajusté à 40ms
                        frames=len(posJoueur), repeat=True)
else:
    print("Animation désactivée: seulement une position disponible.")

try:
    plt.tight_layout()
    plt.show()
except Exception as e:
    print(f"Error during animation: {e}")
finally:
    plt.close('all')