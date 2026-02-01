#include <wiringPi.h>
#include <pcf8574.h>
#include <lcd.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <pthread.h>

#define        AF_BASE    64
#define        AF_RS                (AF_BASE + 0)
#define        AF_RW                (AF_BASE + 1)
#define        AF_E                 (AF_BASE + 2)
#define        AF_LED               (AF_BASE + 3)

#define        AF_DB4               (AF_BASE + 4)
#define        AF_DB5               (AF_BASE + 5)
#define        AF_DB6               (AF_BASE + 6)
#define        AF_DB7               (AF_BASE + 7)

#define PIN_EN1 18
#define PIN_EN2 19
#define PIN_IN1 23
#define PIN_IN2 22
#define PIN_IN3 26
#define PIN_IN4 16
#define DELAY 4000
#define SUIVEUR_HD 6
#define SUIVEUR_BG 21
#define SUIVEUR_HG 5
#define SUIVEUR_BD 20
#define DELAY_ADJUST 100
#define SLOW 405 //486 //506 //405
#define FAST 425 //510 //531 //425
#define VITESSEVIRAGE 430
#define TRIG  27
#define ECHO  24
#define SOUND_SPEED 34300.0  // en cm/s
#define BUZZER 17
#define DISTANCE_LIMITE 15

float* distance = NULL;

typedef enum { FORWARD, BACKWARD, LEFT, RIGHT } Direction;
typedef enum {AV, TG, TD, STOP} Commande;

int init_lcd()
{
	int handle;
    int i;
    
	wiringPiSetup();

    pcf8574Setup(AF_BASE,0x27); //pcf8574 I2C address
    
    handle = lcdInit (2, 16, 4, AF_RS, AF_E, AF_DB4,AF_DB5,AF_DB6,AF_DB7, 0,0,0,0) ;
    
    if (handle < 0)
    {
        fprintf (stderr, "lcdInit failed\n") ;
        exit (EXIT_FAILURE) ;
    }
    
    for(i=0;i<8;i++)
          pinMode(AF_BASE+i,OUTPUT);
    digitalWrite(AF_LED,1);
    digitalWrite(AF_RW,0);
    
    int x = 0;
    int y = 0;

    lcdClear(handle);
    lcdPosition(handle, x, y);
    return handle;
}

void write_on_lcd(int handle, int x, int y, Commande action)
{
	lcdClear(handle);
	lcdPosition(handle, x, y);
	switch (action)
	{
		case AV: 
			lcdPuts(handle, "Avancer |");
			lcdPosition(handle, 8,1);
			lcdPuts(handle, "o");
			break;
		case TD: 
			lcdPuts(handle, "Virage a droite <-");
			break;
		case TG: 
			lcdPuts(handle, "Virage a gauche ->");
			break;
		case STOP: 
			lcdPuts(handle, "Obstacle devant!");
			break;
		default: 
			lcdPuts(handle, "Action invalide");
			break;
	}
}

void* evaluer_distance(void *arg) {
	long startTime, travelTime, stopTime, forceTimeStart, forceTimeEnd;
	bool stopForce;
    
	while(1)
	{
		stopForce = false;
    		digitalWrite(TRIG, HIGH);
    		delayMicroseconds(10);
    		digitalWrite(TRIG, LOW);
   	
       		forceTimeStart = micros();	
    		while(digitalRead(ECHO) == LOW && !stopForce)
    		{
			forceTimeEnd = micros();
			if(forceTimeEnd - forceTimeStart > 500000)
				stopForce = true;	
		}
		
		if(!stopForce)
		{
			startTime = micros();
			while(digitalRead(ECHO) == HIGH)
			{
			}
			stopTime = micros();
			travelTime = stopTime - startTime;
			*distance = (travelTime / 2.0) * (SOUND_SPEED / 1000000.0);
			printf("Distance %f\n", *distance);
		}
		else
			*distance = DISTANCE_LIMITE + 1.0;
	}
	pthread_exit(NULL);
}

void drive_gauche(int speed)
{
    pwmWrite(PIN_EN1, speed);
}

void drive_droite(int speed)
{
    pwmWrite(PIN_EN2, speed);
}

void stop()
{
	drive_droite(0);
	drive_gauche(0);
    digitalWrite(PIN_IN1, LOW);
    digitalWrite(PIN_IN3, LOW);
    digitalWrite(PIN_IN2, LOW);
	digitalWrite(PIN_IN4, LOW);
}

void buzzer()
{
	stop();
	printf("dis lim\n");
	//while(evaluer_distance() < DISTANCE_LIMITE)
	//{
	//	printf("obstacle\n");
	digitalWrite(BUZZER, HIGH);
	delay(300);
	digitalWrite(BUZZER, LOW);
	delay(300);
	//}
}

int setupGpio()
{
    if (wiringPiSetupGpio() == -1) return -1;
    
    pwmSetClock(96);
    
    pinMode(PIN_EN1, PWM_OUTPUT);
    pinMode(PIN_EN2, PWM_OUTPUT);
    pinMode(PIN_IN1, OUTPUT);
    pinMode(PIN_IN2, OUTPUT);
    pinMode(PIN_IN3, OUTPUT);
    pinMode(PIN_IN4, OUTPUT);

	pinMode(SUIVEUR_HG, INPUT);
	pinMode(SUIVEUR_HD, INPUT);
	pinMode(SUIVEUR_BG, INPUT);
	pinMode(SUIVEUR_BD, INPUT);

	pinMode(TRIG, OUTPUT);
	pinMode(ECHO, INPUT);

	pinMode(BUZZER, OUTPUT);

    return 0;
}


void drive(int speed)
{
    pwmWrite(PIN_EN1, speed);
    pwmWrite(PIN_EN2, speed);
}

//tourner avec les 2 roues
void move(Direction direction)
{
    drive_droite(FAST);
    drive_gauche(SLOW);
    switch (direction) {
        case FORWARD:
            digitalWrite(PIN_IN2, HIGH);
            digitalWrite(PIN_IN3, HIGH);
            digitalWrite(PIN_IN1, LOW);
            digitalWrite(PIN_IN4, LOW);
            break;
        case BACKWARD:
            digitalWrite(PIN_IN1, HIGH);
            digitalWrite(PIN_IN4, HIGH);
            digitalWrite(PIN_IN2, LOW);
            digitalWrite(PIN_IN3, LOW);
            break;
        case LEFT:
            digitalWrite(PIN_IN1, HIGH);
            digitalWrite(PIN_IN3, HIGH);
            digitalWrite(PIN_IN2, LOW);
            digitalWrite(PIN_IN4, LOW);
            break;
        case RIGHT:
            digitalWrite(PIN_IN2, HIGH);
            digitalWrite(PIN_IN4, HIGH);
            digitalWrite(PIN_IN1, LOW);
            digitalWrite(PIN_IN3, LOW);
            break;
        default:
            printf("Direction is unknown...");
    }
}

//tourner avec une seule roue
void turn(Direction direction)
{
    switch (direction) {
        case LEFT:
			drive_droite(VITESSEVIRAGE);
			drive_gauche(0);
            digitalWrite(PIN_IN1, LOW);
            digitalWrite(PIN_IN3, HIGH);
            digitalWrite(PIN_IN2, LOW);
            digitalWrite(PIN_IN4, LOW);
            break;
        case RIGHT:
			drive_droite(0);
			drive_gauche(VITESSEVIRAGE);
            digitalWrite(PIN_IN2, HIGH);
            digitalWrite(PIN_IN4, LOW);
            digitalWrite(PIN_IN1, LOW);
            digitalWrite(PIN_IN3, LOW);
            break;
        default:
            printf("Direction is unknown...");
    }
}

//tourner legerement avec une roue plus rapide que l autre
//ou aller tout droit si forwrad (le robot va pas tout droit si on
//met les meme vitesses sur moteur droit et gauche
void adjust(Direction direction)
{
    switch (direction) {
        case LEFT:
			drive_droite(FAST+200);
			drive_gauche(SLOW);
            digitalWrite(PIN_IN1, LOW);
            digitalWrite(PIN_IN3, HIGH);
            digitalWrite(PIN_IN2, HIGH);
            digitalWrite(PIN_IN4, LOW);
            break;
        case RIGHT:
			drive_gauche(FAST+100);
			drive_droite(SLOW);
            digitalWrite(PIN_IN2, HIGH);
            digitalWrite(PIN_IN4, LOW);
            digitalWrite(PIN_IN1, LOW);
            digitalWrite(PIN_IN3, HIGH);
            break;
        case FORWARD:
			drive_droite(FAST);
			drive_gauche(SLOW);
            digitalWrite(PIN_IN2, HIGH);
            digitalWrite(PIN_IN3, HIGH);
            digitalWrite(PIN_IN1, LOW);
            digitalWrite(PIN_IN4, LOW);
            break;
        default:
            printf("Direction is unknown...");
    }
}

bool detecterLigne(int pinSuiveur)
{
	//printf("%d : %d\n", pinSuiveur, digitalRead(pinSuiveur));
	return digitalRead(pinSuiveur);
}

bool detecterIntersection()
{
	if(detecterLigne(SUIVEUR_HG) || detecterLigne(SUIVEUR_HD))
		return true;
	return false;
}

void suivreLigne(bool avancerAvant, float *distance)
{
	if(avancerAvant)
	{
		adjust(FORWARD);
		for(long long int i = 0; i < 150000000; i++){}
		printf("inter : %d\n", detecterIntersection());
		/*while(detecterIntersection())
		{
			printf("avancer avant ici\n");
			printf("%d %d\n", detecterLigne(SUIVEUR_HG), detecterLigne(SUIVEUR_HD));
			if(!detecterLigne(SUIVEUR_BG) && !detecterLigne(SUIVEUR_BD))
				adjust(FORWARD);
			if(detecterLigne(SUIVEUR_BG) && detecterLigne(SUIVEUR_BD))
				adjust(FORWARD);
			else if(!detecterLigne(SUIVEUR_BG))
				adjust(LEFT);
			else if(!detecterLigne(SUIVEUR_BD))
				adjust(RIGHT);
		}
		*/
	}	
	while(!(detecterIntersection()))
	{
		if(*distance <= DISTANCE_LIMITE)
			buzzer();
		else if(!detecterLigne(SUIVEUR_BG) && !detecterLigne(SUIVEUR_BD))
			adjust(FORWARD);
		if(detecterLigne(SUIVEUR_BG) && detecterLigne(SUIVEUR_BD))
			adjust(FORWARD);
		else if(detecterLigne(SUIVEUR_BG))
			adjust(LEFT);
		else if(detecterLigne(SUIVEUR_BD))
			adjust(RIGHT);
	}
	stop();
}

void virage(Direction direction)
{
	if(direction == LEFT)
	{
		turn(LEFT);
		for(long long int i = 0; i < 120000000; i++){}
		while(!detecterLigne(SUIVEUR_BG)){}
		//for(long long int i = 0; i < 30000000; i++){}
		//while(detecterLigne(SUIVEUR_BG) || detecterLigne(SUIVEUR_BD)){}
	}
	else if(direction == RIGHT)
	{
		turn(RIGHT);
		for(long long int i = 0; i < 120000000; i++){}
		while(!detecterLigne(SUIVEUR_BD)){}
		//for(long long int i = 0; i < 30000000; i++){}
		//while(detecterLigne(SUIVEUR_BG) || detecterLigne(SUIVEUR_BG)){}
	}
	else
		printf("Direction inconnue\n");
}

void sortirDuLabyrinthe(Commande *commandes, int tailleCommandes, int lcdHandle, float *distance)
{
	int numCommande;

	numCommande = 0;
	while(numCommande < tailleCommandes)
	{
		if(commandes[numCommande] == AV)
		{
			write_on_lcd(lcdHandle, 0, 0, AV);
			printf("avancer\n");
			if(numCommande >= 1 && commandes[numCommande - 1] == AV)
			{
				printf("true\n");
				suivreLigne(true, distance);
			}
			else
			{
				printf("false\n");
				suivreLigne(false, distance);
			}
		}
		else if(commandes[numCommande] == TD)
		{
			write_on_lcd(lcdHandle, 0, 0, TD);
			printf("droite\n");
			virage(RIGHT);
		}
		else if(commandes[numCommande] == TG)
		{
			write_on_lcd(lcdHandle, 0, 0, TG);
			printf("gauche\n");
			virage(LEFT);
		}
		else
			printf("Commande inconnue\n");
		numCommande++;
	}
}

void IHM_entreeEnCommande(FILE* entreeStandard, Commande* commandes, int* nb_commandes)
{
	char entreeCommande[64];
	int i = 0;
	*nb_commandes = 0;

	while (fgets(entreeCommande, sizeof(entreeCommande), stdin) != NULL) {
		entreeCommande[strcspn(entreeCommande, "\n")] = '\0';

        if (strcmp(entreeCommande, "AV") == 0) {
            commandes[i] = AV;
        } else if (strcmp(entreeCommande, "TG") == 0) {
            commandes[i] = TG;
        } else if (strcmp(entreeCommande, "TD") == 0) {
            commandes[i] = TD;
        } else if (strcmp(entreeCommande, ".") == 0) {
            break;
        } else {
            printf("La commande n'existe pas : %s\n", entreeCommande);
        }
		(*nb_commandes)++;
		i++;
	}
}

int main(int argc, char** argv)
{
    //long long int i;
	distance = (float*)malloc(sizeof(float));
	*distance = 0.0;
    if (setupGpio() == -1) return -1;

	int handle;
	handle = init_lcd();
    //for(long long int i = 0; i < 500000000; i++){}

    pthread_t thread;

    // Créer un thread
    if (pthread_create(&thread, NULL, evaluer_distance, (void*)distance) != 0) {
        perror("Erreur lors de la création du thread");
        return 1;
    }

    adjust(FORWARD);
    //for(i = 0; i < 400000000; i++){}
    //adjust(RIGHT);
    //for(i = 0; i < 1500000000; i++){}
    //printf("%lld\n",i);
    //for(int i = 0; i < 2000000; i++){if(i%500000){printf("%d\n", i);}}
    //suivreLigne(false);
    //turn(LEFT);
    //for(int i = 0; i < 100000; i++){printf("%d\n", i);}
    //Commande commandes[] = {AV, TD, AV, TG, AV, TD, AV, TG, AV, AV, AV, TG, AV, TD, AV};
    //Commande commandes[] = {AV, TG, AV, TD, AV, AV, AV, TD, AV, TG, AV, TD, AV, TG, AV};
    //Commande commandes[] = {AV, TD, AV, TG, AV, TD, AV, TG, AV, AV, TG, AV, TG, AV, TG, AV, TG, AV, TD, AV, TD, AV, AV, TD, AV, TG, AV}; 
    Commande commandes[64];
    int nb_commandes;
    IHM_entreeEnCommande(stdin, commandes, &nb_commandes);
    
    sortirDuLabyrinthe(commandes, nb_commandes, handle, distance);
    //Commande commandes[] = {AV, AV, AV};
    //sortirDuLabyrinthe(commandes, 3);
    
    stop();
    
    return 0;
}
