#include <Wire.h>                       // Bibliothèque pour communication I2C
#include <LiquidCrystal_I2C.h>          // Bibliothèque pour écran LCD I2C
#include <Keypad.h>                     // Bibliothèque pour clavier matriciel

LiquidCrystal_I2C lcd(0x20,16,2);       // Crée l'écran LCD (adresse 0x20, 16 col, 2 lig)

// Définition des touches du clavier 4x4
char keys[4][4]={
 {'1','2','3','A'},                    // 1ère ligne du clavier
 {'4','5','6','B'},                    // 2ème ligne du clavier
 {'7','8','9','C'},                    // 3ème ligne du clavier
 {'*','0','#','D'}                     // 4ème ligne du clavier
};

byte rows[4]={4,5,6,7};                // Broches des 4 lignes du clavier
byte cols[4]={8,9,10,11};              // Broches des 4 colonnes du clavier

Keypad clavier = Keypad(makeKeymap(keys),rows,cols,4,4);  // Crée l'objet clavier

int LED_V = 12;                         // Broche de la LED verte
int LED_R = 13;                         // Broche de la LED rouge
int BUZ = A3;                           // Broche du buzzer
int S1=A0;                              // Broche du capteur siège 1
int S2=A1;                              // Broche du capteur siège 2
int S3=A2;                              // Broche du capteur siège 3

int nbABord = 0;                        // Compteur de passagers à bord
String saisie = "";                     // Stocke l'ID tapé au clavier

int id[3] = {1,2,3};                    // Tableau des IDs des passagers
bool paye[3] = {true,true,false};       // Tableau des paiements (true=payé)
bool bord[3] = {false,false,false};     // Tableau des présences (true=à bord)
int siege[3] = {0,0,0};                 // Tableau des sièges attribués

String dernierL1 = "";                  // Dernier texte affiché sur ligne 1
String dernierL2 = "";                  // Dernier texte affiché sur ligne 2

void ecran(String l1,String l2){        // Fonction pour afficher sur LCD
  lcd.clear();                          // Efface l'écran
  lcd.setCursor(0,0);                   // Place le curseur colonne 0, ligne 0
  lcd.print(l1);                        // Affiche la 1ère ligne
  lcd.setCursor(0,1);                   // Place le curseur colonne 0, ligne 1
  lcd.print(l2);                        // Affiche la 2ème ligne
  dernierL1 = l1;                       // Sauvegarde la ligne 1
  dernierL2 = l2;                       // Sauvegarde la ligne 2
}

void bipOK(){ tone(BUZ,1000,100); }     // Bip de succès (1000Hz, 100ms)
void bipErr(){ tone(BUZ,500,300); }     // Bip d'erreur (500Hz, 300ms)

bool siegeOccupe(int s){                // Vérifie si un siège est occupé
  if(s==1) return analogRead(S1)>512;   // Pour siège 1 : lire capteur > 512
  if(s==2) return analogRead(S2)>512;   // Pour siège 2 : lire capteur > 512
  if(s==3) return analogRead(S3)>512;   // Pour siège 3 : lire capteur > 512
  return false;                         // Si siège inexistant
}

bool siegeLibre(int s){                 // Vérifie si siège non attribué
  for(int i=0;i<3;i++)                  // Parcourt tous les passagers
    if(bord[i] && siege[i]==s) return false;  // Si attribué -> retourne faux
  return true;                          // Sinon retourne vrai (libre)
}

int premierLibre(){                     // Trouve le 1er siège libre
  for(int s=1;s<=3;s++)                 // Parcourt les sièges 1,2,3
    if(siegeLibre(s)) return s;         // Si libre, retourne son numéro
  return 0;                             // Aucun siège libre
}

int trouver(int x){                     // Cherche un passager par son ID
  for(int i=0;i<3;i++)                  // Parcourt les 3 passagers
    if(id[i]==x) return i;              // Si trouvé, retourne son index
  return -1;                            // Pas trouvé
}

void leds(){                            // Gère les LEDs
  bool probleme=false;                  // Variable de problème (faux au départ)

  for(int i=0;i<3;i++)                  // Parcourt les passagers
    if(bord[i] && !paye[i]) probleme=true;  // Si à bord ET impayé -> problème

  for(int s=1;s<=3;s++){                // Parcourt les sièges
    if(siegeOccupe(s)){                 // Si quelqu'un est assis
      bool ok=false;                    // Variable ok = faux au départ
      for(int i=0;i<3;i++)              // Parcourt les passagers
        if(bord[i] && siege[i]==s) ok=true;  // Si passager attribué -> ok vrai
      if(!ok) probleme=true;            // Si pas de passager -> problème
    }
  }

  digitalWrite(LED_V, (!probleme && nbABord>0));  // LED verte : OK ET bus pas vide
  digitalWrite(LED_R, probleme);                  // LED rouge : si problème
}

void ecranPrincipal(){                   // Affiche l'état du bus

  String l1="Bus:"+String(nbABord)+"/3"; // Ligne 1 : nombre de passagers

  int imp=0;                             // Compteur d'impayés
  for(int i=0;i<3;i++)                   // Parcourt les passagers
    if(bord[i] && !paye[i]) imp++;       // Si à bord et impayé -> compte

  if(imp>0) l1+=" !"+String(imp)+"IMP";  // Affiche les impayés
  else if(nbABord==3) l1+=" PLEIN";      // Affiche PLEIN si bus plein
  else l1+=" OK";                        // Sinon affiche OK

  String l2="";                          // Ligne 2 (vide au départ)

  for(int s=1;s<=3;s++){                 // Parcourt les sièges
    l2+="S"+String(s)+":";               // Ajoute "S1:", "S2:" ou "S3:"

    if(siegeOccupe(s)){                  // Si siège physiquement occupé
      bool ok=false;                     // Variable pour vérifier attribution
      for(int i=0;i<3;i++)               // Parcourt les passagers
        if(bord[i] && siege[i]==s) ok=true;  // Si passager attribué -> ok vrai

      if(ok) l2+="O ";                   // O = occupé correctement
      else l2+="X ";                     // X = conflit (pas de passager)
    }
    else l2+="L ";                       // L = libre
  }

  // Si le texte a changé, on rafraîchit l'écran (anti-clignotement)
  if(l1 != dernierL1 || l2 != dernierL2){
    lcd.clear();                         // Efface l'écran
    lcd.setCursor(0,0);                  // Curseur ligne 0
    lcd.print(l1);                       // Affiche ligne 1
    lcd.setCursor(0,1);                  // Curseur ligne 1
    lcd.print(l2);                       // Affiche ligne 2
    dernierL1 = l1;                      // Sauvegarde la nouvelle ligne 1
    dernierL2 = l2;                      // Sauvegarde la nouvelle ligne 2
  }
}

void monter(int x){                      // Fait monter un passager
  int i=trouver(x);                      // Cherche l'index du passager

  if(i==-1){                             // Si ID inexistant
    ecran("ID INCONNU","");              // Affiche erreur
    bipErr();                            // Bip d'erreur
    delay(2000);                         // Attend 2 secondes
    return;                              // Sort de la fonction
  }

  if(nbABord==3){                        // Si bus plein
    ecran("BUS PLEIN","");               // Affiche erreur
    bipErr();                            // Bip d'erreur
    delay(2000);                         // Attend 2 secondes
    return;                              // Sort de la fonction
  }

  if(bord[i]){                           // Si déjà à bord
    ecran("DEJA A BORD","");             // Affiche erreur
    delay(2000);                         // Attend 2 secondes
    return;                              // Sort de la fonction
  }

  int s=premierLibre();                  // Trouve un siège libre

  bord[i]=true;                          // Marque le passager comme à bord
  siege[i]=s;                            // Lui attribue le siège
  nbABord++;                             // Incrémente le compteur

  String l1="ID:"+String(x)+" S"+String(s);  // Construit le message
  if(paye[i]) l1+=" OK";                 // Si payé -> ajoute OK
  else l1+=" IMPAYE";                    // Sinon -> ajoute IMPAYE

  ecran(l1,String(nbABord)+"/3 a bord"); // Affiche confirmation
  bipOK();                               // Bip de succès
  delay(2000);                           // Attend 2 secondes
}

void descendre(int x){                   // Fait descendre un passager
  int i=trouver(x);                      // Cherche l'index du passager

  if(i==-1 || !bord[i]){                 // Si inexistant ou pas à bord
    ecran("PAS A BORD","");              // Affiche erreur
    delay(2000);                         // Attend 2 secondes
    return;                              // Sort de la fonction
  }

  int s=siege[i];                        // Récupère le numéro du siège

  bord[i]=false;                         // Marque le passager comme parti
  siege[i]=0;                            // Libère le siège
  nbABord--;                             // Décrémente le compteur

  ecran("DESCENTE","S"+String(s)+" libere");  // Affiche confirmation
  delay(2000);                           // Attend 2 secondes
}

void setup(){                            // Fonction d'initialisation
  pinMode(LED_V,OUTPUT);                 // Broche LED verte en sortie
  pinMode(LED_R,OUTPUT);                 // Broche LED rouge en sortie

  lcd.init();                            // Initialise l'écran LCD
  lcd.backlight();                       // Allume le rétro-éclairage

  ecran("TRAVEL BOARD","Pret...");       // Affiche message de bienvenue
  delay(2000);                           // Attend 2 secondes
}

void loop(){                             // Boucle principale (infinie)

  char t = clavier.getKey();             // Lit la touche pressée

  if(t){                                 // Si une touche a été pressée
    if(t>='0' && t<='9'){                // Si c'est un chiffre (0-9)
      saisie+=t;                         // Ajoute le chiffre à la saisie
      ecran("SCAN ID","ID:"+saisie);     // Affiche l'ID en cours de saisie
    }
    else if(t=='#'){                     // Si c'est la touche # (monter)
      monter(saisie.toInt());            // Appelle la fonction monter
      saisie="";                         // Réinitialise la saisie
    }
    else if(t=='*'){                     // Si c'est la touche * (descendre)
      descendre(saisie.toInt());         // Appelle la fonction descendre
      saisie="";                         // Réinitialise la saisie
    }
  }
  leds();                                // Met à jour les LEDs
  ecranPrincipal();                      // Met à jour l'affichage
  delay(200);                            // Attend 200ms avant prochain tour
}
