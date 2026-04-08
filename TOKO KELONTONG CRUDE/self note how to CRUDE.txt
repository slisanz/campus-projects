
file handling

file yang bisa ditulis dan nanti bisa digunakan kembali

1-buka file
2-proses file
3-tutup file

1-buka file-------------------------------------------------------

buka file itu 
fisrt
FILE *namaVar;
second
namaVar = fopen("file.txt","r");

nah... 'r' disini bisa diganti sesuai kebutuhan
untuk menyimpan file teks    >> w,  a,  r  		   w+   a+   r+    
untuk menyimpan file biner   >> wb, ab, rb	       wb+  ab+  rb+    

2-proses file-----------------------------------------------------

1. untuk proses file teks
untuk "w" (menulis/menimpa)
misal kita mempunyai file eksternal t2contoh.txt berisi:
rusli sanjaya merupakan manusia
manusia yang berusaha berada di jalan yang lurus



dengan kode:
#include <stdio.h>

int main(){
	char string[255]="menjadi manusia yang taat";


	FILE *acuan;
	acuan = fopen("t2contoh.txt","w");

	fprintf(acuan,"ayo %s",string);

	fclose(acuan);

	printf("program selesai\n");
	return 0;
}
hasil run
program selesai

yang menarik disini t2contoh.txt akan kosong dan ditulis ulang menjadi
ayo menjadi manusia yang taat


untuk "a" (menambah)
misal kita mempunyai file eksternal t3contoh.txt berisi:
rusli sanjaya merupakan manusia
manusia yang berusaha berada di jalan yang lurus



dengan kode:
#include <stdio.h>

int main(){
	char string[255]="menjadi manusia yang taat";


	FILE *acuan;
	acuan = fopen("t3contoh.txt","a");

	fprintf(acuan,"ayo %s",string);

	fclose(acuan);

	printf("program selesai\n");
	return 0;
}
hasil run
program selesai

disini t3contoh.txt akan berubah menjadi
rusli sanjaya merupakan manusia
manusia yang berusaha berada di jalan yang lurus


ayo menjadi manusia yang taat


untuk "r" (membaca)
misal kita mempunyai file eksternal t4contoh.txt berisi:
rusli sanjaya merupakan manusia
manusia yang berusaha berada di jalan yang lurus



dengan kode:
#include <stdio.h>


int main(){
	char string[255];
	FILE *acuan;
	acuan= fopen("t4contoh.txt", "r");

	while(fgets(string,255,acuan)!=0){
		printf("%s",string);
	}
	fclose(acuan);

	printf("program selesai\n");
return 0;
}
hasil run
rusli sanjaya merupakan manusia
manusia yang berusaha berada di jalan yang lurus


program selesai

2. untuk proses file biner
misal memiliki file bernama t5DaftarHarga.txt berisi kosong
dan memiliki 3 kodingan yang di run berurutan sebagai berikut

untuk "wb" (menulis/menimpa)
#include <stdio.h>

struct kumVariabel{
	char menu[30];
	float hrg;
}data;


int main(){
	printf("masukan jumlah menu yang tersedia: ");
	int n; scanf("%d",&n);	getchar();

	FILE *acuan;
	acuan=fopen("t5DaftarHarga.txt","wb");

	for(int z=0;z<n;z++){
		printf("nama menu : ");
		gets(data.menu);
		printf("harga menu: ");
		scanf("%f",&data.hrg); getchar();
		fwrite(&data,sizeof(data),1,acuan);
	}

	fclose(acuan);
	printf("program selesai\n");

	return 0;
}
hasil run
masukan jumlah menu yang tersedia: 3
nama menu : nasgor
harga menu: 17
nama menu : baso
harga menu: 30
nama menu : nasduk
harga menu: 7
program selesai

untuk "ab" (menambah)
#include <stdio.h>

struct kumVariabel{
	char menu[30];
	float hrg;
}data;


int main(){
	printf("masukan jumlah menu yg ingin di tambah: ");
	int n; scanf("%d",&n);	getchar();

	FILE *acuan;
	acuan=fopen("t5DaftarHarga.txt","ab");

	for(int z=0;z<n;z++){
		printf("nama menu : ");
		gets(data.menu);
		printf("harga menu: ");
		scanf("%f",&data.hrg); getchar();
		fwrite(&data,sizeof(data),1,acuan);
	}

	fclose(acuan);
	printf("program selesai\n");

	return 0;
}
hasil run
masukan jumlah menu yg ingin di tambah: 1
nama menu : naskun
harga menu: 7
program selesai

untuk "rb" (membaca)
#include <stdio.h>

struct kumVariabel{
	char menu[30];
	float hrg;
}data;

int main(){
	FILE *acuan;
	acuan= fopen("t5DaftarHarga.txt","rb");

	while(fread(&data,sizeof(data),1,acuan)==1){
		printf("nama menu : %s\n",data.menu);
		printf("harga menu: %.2f\n",data.hrg);
	}

	fclose(acuan);
	printf("program selesai\n");

	return 0;
}
hasil run
nama menu : nasgor
harga menu: 17.00
nama menu : baso
harga menu: 30.00
nama menu : nasduk
harga menu: 7.00
nama menu : naskun
harga menu: 7.00
program selesai


3-tutup file---------------------------------------------------
fclose();

didalam kurung adalah nama variabel yang dideklarasikan dengan file
contoh:
FILE *acuan;
fclose(acuan);





*cara hapus eleman di dlm file*

buka file1
buka file2

tulis semua yg ada di file 1 ke file 2 kecuali yang ingin dihapus

tutup file1 dan file2

hapus file1
ubah file2 jadi file1


* remove() dan rename()*
sintak hapus 
remove("... .txt");

sintak ganti nama
rename("... .txt", "... .txt");
		 ^			 ^
		 |           |
	 namaLama	namaBaru

* WARNING *

JANGAN LUPA TUTUP FILE 
KLW LUPA EFEKNYA FILE TERSEBUT G BISA DI REMOVE ATAU DI RENAME











*  *
rewind(acuan1);		untuk mengulangatau membaca kembali ke awal acuan1 adalah nama pointer



*   *
if(acuan1 == 0){				//untuk melakukan chek apakah file yang di link ke pointer acuan1 ada atau tidak
	printf("file belum ada/eror opening file");
}



*  *
misal memiliki file yang disimpan dalam betuk teks bukan biner dan file tersebut 0 baris
jika kita melakukan read, loop yang dilakukan 0
misal memiliki file yang disimpan dalam betuk teks bukan biner dan file tersebut 2 baris
jika kita melakukan read, loop yang dilakukan 1

