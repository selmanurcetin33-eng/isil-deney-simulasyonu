#include <stdio.h>
#include <stdlib.h>

//SABIT DEGERLER
const int MALZEME_SAYISI = 8;
const double C_SU = 4186.0;

//MALZEME ISIMLERI
const char *malzemeler[8] = {
"Aluminyum",
"Bakir",
"Demir",
"Gumus",
"Altin",
"Kursun",
"Titanyum",
"Cam"};

//OZGUL ISI DEGERLERI
double c[8] ={
900, 385, 450, 235,
129, 128, 523, 840};
//OZKUTLE DEGERLERI
double rho[8] = {
2700, 8960, 7870, 10490,
19300, 11340, 4510, 2500};
//BOYCA UZAMA KATSAYILARI
double alfa[8] = {
23e-6, 17e-6, 12e-6, 19e-6,
14e-6, 29e-6, 8.6e-6, 9e-6};
//ISI ILETKENLIK DEGERLERI
double k[8] = {
237, 401, 80, 429,
318, 35, 22, 1.0};

void enBuyukENkucuk(const double *sonuclar, int n,
                    int *maxIndis, int *minIndis)
{
    int i;
    *maxIndis = 0;
    *minIndis = 0;

    for (i=1; i<n ; i++)
    {
        if(*(sonuclar + i) > *(sonuclar + *maxIndis))
        {
            *maxIndis = i;
        }
        if(*(sonuclar+i) < *(sonuclar + *minIndis))
        {
            *minIndis = i;
        }
    }
}
void sonuclariYazdir(const char *malzemeler[],
                     const double *sonuclar,
                     const char *birim)
{
    int i;
    for(i=0 ; i<8 ; i++)
    {
        printf("%-12s : %.2f %s\n",
               *(malzemeler+i),
               *(sonuclar+i),
               birim);
    }
}
void sonuclariKarsilastir(const char *malzemeler[],
                          const double *sonuclar,
                          const char *birim)
{
  int maxIndis ,minIndis;
  enBuyukENkucuk(sonuclar, 8 , &maxIndis, &minIndis);
  printf("\nEn Buyuk: %s (%.2f %s)\n",
         *(malzemeler + maxIndis),
         *(sonuclar + maxIndis),
         birim);
  printf("En kucuk: %s (%.2f %s)\n",
         *(malzemeler + minIndis),
         *(sonuclar + minIndis),
         birim);
}
void isiMiktariDeneyi(const char *malzemeler[],
                      const double *c,
                      double *m,
                      double *deltaT)
{
    double *sonuclar;
    int i;

    sonuclar = (double *)malloc(8 * sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    printf("\n--- ISI MIKTARI DENEYI ---\n");

    printf("Kutleyi giriniz (kg): ");
    scanf("%lf" , m);
    *m = (*m < 0)? -*m : *m;

    printf("Sicaklik degisimini giriniz (C): ");
    scanf("%lf", deltaT);

    for (i=0 ; i<8 ; i++)
    {
        *(sonuclar+i) = (*m) * (*(c+i)) * (*deltaT); //Q= m*c*deltaT
    }
    printf("\nGirilen kutle: %.2f kg\n", *m);
    printf("Sicaklik degisimi: %.2f C\n", *deltaT);

    printf("\n--- DENEY SONUCLARI ---\n");
    sonuclariYazdir(malzemeler, sonuclar, "J");
    if(*deltaT < 0)
        printf("Cisim isi verdi.\n");
    else if(*deltaT > 0)
        printf("Cisim isi aldi.\n");

   sonuclariKarsilastir(malzemeler, sonuclar, "J");
   free(sonuclar);
}
void sicaklikDegisimDeneyi(const char *malzemeler[],
                           const double *c,
                           double *Q,
                           double *m)
{
    double *sonuclar;
    int i;

    sonuclar = (double*)malloc(8*sizeof(double));
    if(sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    printf("\n--- SICAKLIK DEGISIMI DENEYI ---\n");

    printf("Cisme verilen isi miktarini giriniz (J): ");
    scanf("%lf", Q);
    printf("Kutleyi giriniz (kg): ");
    scanf("%lf", m);

    *m = (*m < 0) ? -*m: *m;
    while(*m == 0)
    {
        printf("Kutle sifir olamaz! Tekrar giriniz: ");
        scanf("%lf", m);
        *m = (*m<0)? -*m: *m;
    }
    for(i=0; i<8 ; i++)
    {
        *(sonuclar+i)= (*Q) / ((*m) * (*(c+i)));    //Q= m*c*deltaT
    }
    printf("\n--- DENEY SONUCLARI ---\n");
    sonuclariYazdir(malzemeler, sonuclar, "C");
    sonuclariKarsilastir(malzemeler, sonuclar, "C");
    free(sonuclar);
}
void kutleOlcumDeneyi(const char *malzemeler[],
                      const double *rho,
                      double *V)
{
    double *sonuclar;
    int i;

    sonuclar =(double*)malloc(8* sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    printf("\n--- KUTLE OLCUM DENEYI ---\n");
    printf("Numune hacmini giriniz (m3): ");
    scanf("%lf", V);

    *V =(*V<0)? -*V : *V;

    for (i=0; i<8; i++)
    {
        *(sonuclar+i)= (*(rho+i)) * (*V);     //deltaT= Q/(m*c)
    }
    printf("\nGirilen hacim: %.6f m3\n", *V);
        printf("\n--- DENEY SONUCLARI ---\n");
        sonuclariYazdir(malzemeler, sonuclar, "kg");
        sonuclariKarsilastir(malzemeler, sonuclar, "kg");
        free(sonuclar);
}
void isiSigasiDeneyi(const char *malzemeler[],
                     const double *rho,
                     const double *c,
                     double *V)
{
    double *sonuclar;
    double kutle;
    int i;

    sonuclar =(double*)malloc(8*sizeof(double));
    if (sonuclar == NULL)
       {
        printf("Bellek ayrilamadi!\n");
        return;
       }
    printf("\n--- ISI SIGASI DENEYI ---\n");
    printf("Numune hacmini giriniz (m3): ");
    scanf("%lf", V);
    *V =(*V <0)? -*V : *V;
    for (i=0; i<8 ; i++)
    {
        kutle =(*(rho+i))*(*V);
        *(sonuclar+i)= kutle * (*(c+i));    //C =rho*V*c o da esittir C = m*c

    }
    printf("\Girilen hacim: %.6f m3\n", *V);
    printf("\n--- DENEY SONUCLARI ---\n");
    sonuclariYazdir(malzemeler, sonuclar, "J/K");
    sonuclariKarsilastir(malzemeler, sonuclar, "J/K");
    free(sonuclar);
}
void boycaUzamaDeneyi(const char *malzemeler[],
                      const double *alfa,
                      double *L0,
                      double *deltaT)
{
    double *sonuclar;
    double deltaL;
    double sonBoy;
    int i;
    sonuclar = (double*)malloc(8*sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    printf("\n--- BOYCA UZAMA DENEYI ---\n");

    printf("Cubugun ilk boyunu giriniz (m): ");
    scanf("%lf", L0);

    *L0 = (*L0<0)? -*L0 : *L0;

    printf("Sicaklik degisimini giriniz (C): ");
    scanf("%lf", deltaT);

    for (i=0 ; i<8 ; i++)
    {
        deltaL = (*L0) * (*(alfa+i)) * (*deltaT);
        sonBoy = (*L0)+ deltaL;
        *(sonuclar+i)= deltaL * 1000;
    }
    printf("\nGirilen ilk boy: %.2f m\n", *L0);
    printf("Sicaklik degisimi: %.2f C\n", *deltaT);

    printf("\n--- DENEY SONUCLARI ---\n");
    for(i=0 ; i<8 ; i++)
    {
        deltaL = *(sonuclar+i);
        sonBoy = (*L0)+(deltaL / 1000);

        printf("%-12s : Delta L = %.2f mm | Son boy = %.6f m\n",
               *(malzemeler+i),
               deltaL,
               sonBoy);
    }
    sonuclariKarsilastir(malzemeler, sonuclar, "mm");
    free(sonuclar);
}
void hacimceGenlesmeDeneyi(const char *malzemeler[],
                           const double *alfa,
                           double *V0,
                           double *deltaT)
{
    double *sonuclar;
    int i;

    sonuclar = (double*)malloc(8*sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    printf("\n--- HACIMCE GENLESME DENEYI ---\n");
    printf("Ilk hacmi giriniz(m3): ");
    scanf("%lf", V0);
    *V0 = (*V0<0 ? -*V0 : *V0);

    printf("Sicaklik degisimini giriniz (C): ");
    scanf("%lf", deltaT);
    for(i=0 ; i<8 ; i++)
    {
        *(sonuclar+i) = (*V0)*(3*(*(alfa+i)))*(*deltaT)*1000000; //cm3 cismasi icin klavyeden girilen m degeri 1000000 ile carpilir.
    }
    printf("\nGirilen ilk hacim: %.6f m3\n", *V0);
    printf("Sicaklik degisimi: %.2f C\n", *deltaT);

    printf("\n--- DENEY SONUCLARI ---\n");
    sonuclariYazdir(malzemeler, sonuclar, "cm3");
    sonuclariKarsilastir(malzemeler, sonuclar, "cm3");
    free(sonuclar);
}
void isiIletimDeneyi(const char *malzemeler[],
                     const double *k,
                     double *A,
                     double *d,
                     double *T1,
                     double *T2)
{
    double *sonuclar;
    int i;

    sonuclar = (double*)malloc(8 * sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    printf("\n--- ISI ILETIMI DENEYI ---\n");

    printf("Levhanin alanini giriniz (m2): ");
    scanf("%lf", A);

    *A = (*A<0) ? -*A : *A;
    printf("Levhanin kalinligini giriniz (m): ");
    scanf("%lf", d);
    *d = (*d<0) ? -*d : *d;
    while (*d==0)
    {
        printf("Kalinlik sifir olamaz! Tekrar giriniz: ");
        scanf("%lf", d);
        *d = (*d<0) ? -*d : *d;
    }
    printf("Sicak tarafin sicakligini giriniz (C): ");
    scanf("%lf", T1);

    printf("Soguk tarafin sicakligini giriniz (C): ");
    scanf("%lf", T2);

    for(i=0; i<8 ; i++)
    {
    *(sonuclar+i)=(*(k+i))* (*A) * ((*T1)-(*T2)) / (*d);   //P = (k*A*(T1-T2)) / d
    }
    printf("\nGirilen alan: %.2f m2\n", *A);
    printf("Girilen kalinlik: %.4f m\n", *d);
    printf("Sicak taraf: %.2f C\n", *T1);
    printf("Soguk taraf: %.2f C\n", *T2);

    printf("\n--- DENEY SONUCLARI ---\n");
    sonuclariYazdir(malzemeler, sonuclar, "W");
    sonuclariKarsilastir(malzemeler, sonuclar, "W");
    free(sonuclar);
}
void isiticiSuresiDeneyi(const char *malzemeler[],
                         const double *c,
                         double *m,
                         double *deltaT,
                         double *P)
{
    double *sonuclar;
    int i;
    int dakika;
    double kalanSaniye;

    sonuclar = (double*)malloc(8*sizeof(double));
    if(sonuclar == NULL)
    {
        printf("Bellek ayrilamadi!\n");
        return;
    }
    printf("\n--- ISITICI SURESI DENEYI ---\n");

    printf("Kutleyi giriniz (kg): ");
    scanf("%lf", m);
    *m = (*m<0) ? -*m : *m;

    printf("Istenen sicaklik artisini giriniz (C): ");
    scanf("%lf",deltaT);

    while (*deltaT<0)
    {
        printf("Sicaklik artisi negatif olamaz! Tekrar giriniz: ");
        scanf("%lf", deltaT);
    }
    printf("Isitici gucunu giriniz (W): ");
    scanf("%lf", P);
    *P = (*P<0) ? -*P : *P;
    while (*P==0)
    {
        printf("Isiticinin gucu sifir olamaz! Tekrar giriniz: ");
        scanf("%lf", P);
        *P = (*P<0) ? -*P : *P;
    }
    for(i=0; i<8 ; i++)
    {
        *(sonuclar+i)= (*m) * (*(c+i)) * (*deltaT) / (*P);   //t = (m*c*deltaT)/P
    }
    printf("\nGirilen kutle: %.2f kg\n", *m);
    printf("Sicaklik artisi: %.2f C\n", *deltaT);
    printf("Isitici gucu: %.2f W\n", *P);

    printf("\n--- DENEY SONUCLARI ---\n");
    for(i=0 ; i<8 ; i++)
    {
        dakika = (int)(*(sonuclar+i)/60);
        kalanSaniye = *(sonuclar+i)-(dakika*60);

        printf("%-12s : %.2f saniye | %02d:%05.2f\n",
               *(malzemeler+i),
               *(sonuclar+i),
               dakika,
               kalanSaniye);
    }
    sonuclariKarsilastir(malzemeler, sonuclar, "s");
}
void isilDengeDeneyi(const char *malzemeler[],
                     const double *c,
                     double *m1,
                     double *m2,
                     double *T1,
                     double *T2)
{
    double *sonuclar;
    int i;

    sonuclar =(double*)malloc(8*sizeof(double));
    if (sonuclar == NULL)
    {
        printf("Bellek ayrilmadi!\n");
        return;
    }
    printf("\n--- ISIL DENGE DENEYI ---\n");

    printf("Malzemenin kutlesini giriniz (kg): ");
    scanf("%lf", m1);
    *m1 = (*m1<0) ? -*m1 : *m1;

    printf("Malzemenin sicakligini giriniz(C): ");
    scanf("%lf", T1);

    printf("Suyun kutlesini giriniz (kg): ");
    scanf("%lf", m2);
    *m2 =(*m2<0) ? -*m2 : *m2;

    printf("Suyun sicakligini giriniz (C): ");
    scanf("%lf", T2);

    while(*m1 == 0 && *m2 == 0)
    {
        printf("Kutleler sifir olamaz!\n");
        printf("Malzemenin kutlesini tekrar giriniz: ");
        scanf("%lf", m1);
        *m1 = (*m1<0) ? -*m1 : *m1;
        printf("Suyun kutlesini tekrar giriniz: ");
        scanf("%lf", m2);
        *m2 =(*m2<0) ? -*m2 : *m2;
    }
    for(i=0 ; i<8 ; i++)
    {
        *(sonuclar+i)= ((*m1) * (*(c+i)) * (*T1)+         //Tson = ((m1*c*T1)+(m2*csu*T2))/((m1*c)+(m2*csu))
                        (*m2)* C_SU * (*T2)) /
                        ((*m1) * (*(c+i))+ (*m2)* C_SU);
    }
    printf("\nMalzeme kutlesi: %.2f kg\n", *m1);
    printf("Malzeme sicakligi: %.2f C\n", *T1);
    printf("Su kutlesi: %.2f kg\n", *m2);
    printf("Su sicakligi: %.2f C\n", *T2);

    printf("\n--- DENEY SONUCLARI ---\n");
    sonuclariYazdir(malzemeler, sonuclar, "C");
    sonuclariKarsilastir(malzemeler, sonuclar, "C");

    if(*T1 > *T2)
        printf("\nMalzeme isi verdi, su isi aldi.\n");
        else if(*T1 < *T2)
        printf("\nMalzeme isi aldi, su isi verdi.\n");
        else
            printf("\nIsi alisverisi olmadi.\n");
        free(sonuclar);



}
// ANA PROGRAM
int main()
{
    char muhendis[101];
    int sicilNo;
    int secim;
    int deneySayisi = 0;
//MUHENDIS BILGILERI
printf("ISIL DENEY SIMULASYONU\n");

printf("Muhendis adini giriniz: ");
fgets(muhendis, sizeof(muhendis),stdin);
printf("Laboratuvar sicil numarasini giriniz: ");
scanf("%d",&sicilNo);

//DENEY TUTANAGI
printf("\n========== DENEY TUTANAGI ==========\n");
printf("Muhendis: %s\n", muhendis);
printf("Sicil No: %d\n", sicilNo);

//DENEY MENUSU
do
{
    printf("\n========== DENEY MENUSU ==========\n");

    printf("1 - Isi Miktari Deneyi\n");
    printf("2 - Sicaklik Degisimi Deneyi\n");
    printf("3 - Kutle Olcum Deneyi\n");
    printf("4 - Isi Sigasi Deneyi\n");
    printf("5 - Boyca Uzama Deneyi\n");
    printf("6 - Hacimce Genlesme Deneyi\n");
    printf("7 - Isi Iletimi Deneyi\n");
    printf("8 - Isitici Suresi Deneyi\n");
    printf("9 - Isil Denge Deneyi\n");
    printf("0 - Programdan Cikis\n");

    printf("Seciminiz: ");
    scanf("%d", &secim);

    if(secim >= 1 && secim<=9)
        printf("\nSecilen deney: %d\n", secim);

    //SECIM KONTROLÜ
    if(secim == 1)
    {
        deneySayisi++;
        double m, deltaT;
        isiMiktariDeneyi(malzemeler, c, &m, &deltaT); // malzemeler ve c zaten bir dizi old. icin fonksiyona gönderildiğinde zaten ilk elemanın
                                                      //adresine donusur ama m ve deltaT normal double degiskeni fonksiyonun icinde bu degiskenlere
    }                                                 // deger atanabilmesi icin adreslerini gonderiyoruz.
    else if (secim == 2)
    {
        deneySayisi++;
        double Q, m;
        sicaklikDegisimDeneyi(malzemeler, c, &Q, &m);
    }
    else if(secim == 3)
    {
        deneySayisi++;
        double V;
        kutleOlcumDeneyi(malzemeler, rho, &V);
    }
    else if(secim == 4)
    {
        deneySayisi++;
        double V;
        isiSigasiDeneyi(malzemeler, rho, c, &V);
    }
    else if(secim == 5)
    {
        deneySayisi++;
        double L0, deltaT;
        boycaUzamaDeneyi(malzemeler, alfa, &L0, &deltaT);
    }
    else if (secim == 6)
    {
        deneySayisi++;
        double V0, deltaT;
        hacimceGenlesmeDeneyi(malzemeler, alfa, &V0, &deltaT);
    }
    else if(secim == 7)
    {
        deneySayisi++;
        double A, d, T1, T2;
        isiIletimDeneyi(malzemeler, k, &A, &d, &T1, &T2);
    }
    else if(secim == 8)
    {
        deneySayisi++;
        double m, deltaT, P;
        isiticiSuresiDeneyi(malzemeler, c, &m, &deltaT, &P);
    }
    else if(secim == 9)
    {
        deneySayisi++;
        double m1, T1, m2, T2;
        isilDengeDeneyi(malzemeler, c, &m1, &T1, &m2, &T2);
    }
}while (secim != 0);

//PROGRAMDAN CIKIS
printf("\n========== OTURUM OZETI ==========\n");
printf("Toplam yapilan deney sayisi: %d\n", deneySayisi);
printf("Program sona erdi \n");

    return 0;
}
