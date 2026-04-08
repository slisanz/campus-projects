

// tersedia 4 ROLL:
// -Boss
// -Karyawan (TERDAPAT 2 ROLL UNTUK KARYAWAN)
//			 >> Karyawan gudang
//			 >> Karyawan pengiriman (courier)
// -pelanggan


// id: rusli   	pw: sanjaya   	<<-- untuk login Boss(default id/pw AWAL) bersifat dinamis


#include <stdio.h>
#include <string.h>
#include <stdlib.h>


struct riwayatTransaksi{
	char 	namaPemesan[50];
	char 	alamat[50];
	int  	nominal;
}data9;

struct dataKaryawan{
	char 	nama[50];
	char 	pendidikan[50];
	char 	deskripsi[50];
	char 	status[50];
	char 	id[50];
	char 	pw[50];
}data1;

struct dataPelanggan{
	char 	nama[50];
	int     saldo;
	char 	id[50];
	char 	pw[50];	
}data2;

struct daftarBarang{
	char 	nama[50];
	int 	harga;
}data3;

struct perluDkirim{
	char 	namaPemesan[50];
	char 	alamat[50];
	int  	nominal;
}data4;

struct dataBoss{
	char idBoss[50];
	char pwBoss[50];
}data7;

void loginBoss(int *op,char *id,char *pw);
void loginKaryawan(int *op,char *id,char *pw);
void loginPelanggan(int *op,char *id,char *pw);

void bossDashboard(int operasi,char *id,char *pw);
void karyawanGudangDashboard(int operasi,char *id,char *pw);
void karyawanPengirimanDashboard(int operasi,char *id,char *pw);
void pelangganDashboard(int operasi,char *id,char *pw);

//-------------------------------------------------

void registerKaryawanDanPelanggan();
void announcement();

//-------------------------------------------------

void listPendaftaranKaryawan();
void listDaftarResmiKaryawan();
void pecatKaryawan();
void ubahRollKaryawan();
void lihatRiwayatPembelian();
void ubahIdPwBoss(char *identitas,char *pasword);
void lihatAkunPelanggan();

void masukanDaftarBarang();
//=====================================================satu paket
void lihatDaftarBarang();
void bubbleSortBarang(int n, char temp[][50], int hrg[]);
void swapBarang(int i, int j, char temp[][50], int hrg[]);
//=====================================================
void hapusBarang();

void lihatProfilKaryawan(char *identitas,char *pasword);
void tulisUlangProfil(char *identitas,char *pasword);
void ubahIdPw(char *identitas,char *pasword);

void barangYangPerluDikirim();

void ambilDataPelanggan(int *ps, char *identitas, char *pasword , char *user);
void topup(int *ps);
void simpanDataPelanggan(int *ps, char *identitas, char *pasword);

void pesanBarang();

void hapusPesananDiKeranjang();
void lihatKeranjangDanCheckout(int *saldo, char *user);
void kosongkanKeranjang();

void gantiNama(char *identitas, char *pasword, char *user, int *saldo);
void gantiPwIdPelanggan(char *identitas, char *pasword, char *user, int *saldo);

void chatToko(int op,char *identitas,char *pasword);

void buatFile();

int main(){
	buatFile();

	int input1=0;
	int operasi=0;
	char iden[50]={};
	char pasw[50]={};
										//memilih menu login
	do{
		printf("MENU UTAMA\n");
		printf("1) Login sebagai Boss\n");
		printf("2) Login sebagai Karyawan\n");
		printf("3) Login sebagai Pelanggan\n");
		printf("4) Register Karyawan dan Pelanggan\n");
		printf("5) ANNOUNCEMENT\n");
		printf("Input: ");
		scanf("%d",&input1); getchar();
	}while( (input1<1) || (input1>5) );


										//masuk salah satu fitur login, registrasi atau announcement
	switch(input1){						
	case 1:
			loginBoss(&operasi,&iden[0],&pasw[0]);
	 		break;//BREAK
	case 2:
			loginKaryawan(&operasi,&iden[0],&pasw[0]);
	 		break;//BREAK
	case 3:
			loginPelanggan(&operasi,&iden[0],&pasw[0]);
	 		break;//BREAK
	case 4:
			registerKaryawanDanPelanggan();
			operasi=-1;
			break;//BREAK
	case 5:
			announcement();
			operasi=-1;
			break;//BREAK
	}
										//Dasboard ditentukan oleh operasi
	switch(operasi){
	case 1:
			// printf("1tes\n");
			bossDashboard(operasi,&iden[0],&pasw[0]);
	 		break;//BREAK
	case 2:
			// printf("2tes\n%s\n%s\n",id,pw);
			karyawanGudangDashboard(operasi,&iden[0],&pasw[0]);
	 		break;//BREAK
	case 3:
			// printf("3tes\n%s\n%s\n",id,pw);
			karyawanPengirimanDashboard(operasi,&iden[0],&pasw[0]);
			break;//BREAK
	case 4:
			// printf("3tes\n%s\n%s\n",id,pw);
			pelangganDashboard(operasi,&iden[0],&pasw[0]);
	 		break;//BREAK
	}

	if(  (operasi==-1) ||(operasi==0) || (operasi>=1) )	{ //Buat program terus berjalan dengan teknik rekursif

		if 		(operasi==-1) {
				
		}
		else if (operasi==0) {
				printf("\nGAGAL MELAKUKAN LOGIN\n\n");
		}
		else if (operasi>=1) {
				printf("\nTELAH KELUAR DARI MENU DASHBOARD\n\n");
		}
		
			int ulang=0;
			do{

				printf("1) masukan satu untuk ke menu awal\n");
				printf("2) masukan dua untuk keluar program\n");
				printf("Input: ");
				scanf("%d",&ulang);		getchar();

			}while( (ulang!=1) && (ulang!=2) );

			if(ulang==1){
				system("cls");
				main();					//REKURSIF PART 
				return 0;
			}
	}
	
	return 0;
}



void loginBoss(int *op,char *id,char *pw){
	int cek=0;

	FILE *acuan01= fopen("dataBoss.txt","rb");

	if(acuan01 == 0 ){
					
		cek=1;
	}

	fclose(acuan01);

	if(cek==1){
			FILE *acuan02= fopen("dataBoss.txt","wb");

			// data7.idBoss="rusli";
			strcpy(data7.idBoss,"rusli");

			// data7.pwBoss="sanjaya";
			strcpy(data7.pwBoss,"sanjaya");

			fwrite(&data7,sizeof(data7),1,acuan02);
			fclose(acuan02);
	}

	int coba=3;

	do{
		printf("Login sebagai Boss\n");
		printf("Masukan id: ");	gets(id);
		printf("Masukan pw: "); gets(pw);

		FILE *acuan1=fopen("dataBoss.txt","rb");

		while( fread(&data7,sizeof(data7),1,acuan1)==1){
				if( ( strcmp(id,data7.idBoss)==0 ) && ( strcmp(pw,data7.pwBoss)==0 ) ){
				printf("\nBerhasil login sebagai Boss\n");
				*op=1;
			}
		}

		fclose(acuan1);

		if(*op!=1){
					
			printf("\nMasukan input dengan benar! sisa percobaan %d\n",--coba);

		}

	}while( (*op!=1) && (coba>0) );
}




void loginKaryawan(int *op,char *id,char *pw){

	int coba=3;
	int tmb=0;

	do{
		printf("Login sebagai karyawan\n");
		printf("Masukan id: ");	gets(id);
		printf("Masukan pw: "); gets(pw);

		FILE *acuan1=fopen("dataKaryawan.txt","rb");

		while(fread(&data1,sizeof(data1),1,acuan1)==1){
			if( (strcmp(data1.id,id)==0) && (strcmp(data1.pw,pw)==0) ){

				if( ((strcmp(data1.status,"PENDAFTAR karyawan gudang")==0) || (strcmp(data1.status,"PENDAFTAR karyawan pengiriman")==0)  ) ){
					printf("\nNama pemilik  akun: %s\n",data1.nama);
						char sensor[50]={};
						strcpy(sensor,data1.pw);
						int a=strlen(sensor);
						for(int z=2;z<a;z++){
							sensor[z]='*';
						}
   					printf("		id: %s\n		pw: %s(sensor)\n",data1.id,sensor);
					printf("\nBELUM BISA LOG IN KARENA BELUM RESMI MENJADI\n");
					printf("KARYAWAN TUNGGU BOSS MELAKUKAN ACC BERKAS!\n");
					printf("BERITA KELULUSAN BISA DICEK DI announcement\n\n");
					*op=-1;
					tmb=1;
				}else if( (strcmp(data1.status,"Karyawan gudang")==0) ){
					printf("\nBerhasil login sebagai Karyawan Gudang\n");
					printf("Dengan akun: %s\n\n",data1.nama);
					*op=2;					
				}else if( (strcmp(data1.status,"Karyawan pengiriman")==0) ){
					printf("\nBerhasil login sebagai Karyawan Pengiriman\n");
					printf("Dengan akun: %s\n\n",data1.nama);
					*op=3;
				}
			}
		}
		fclose(acuan1);

		if(tmb==1){
			break;
		}
		

		if( ((*op!=2) && (*op!=3)) && (coba>0) ){
			printf("\nMasukan input dengan benar! sisa percobaan %d\n",--coba);

		}
		
	}while(  ((*op!=2) && (*op!=3)) && (coba>0) );

}

void loginPelanggan(int *op, char *id, char *pw){

	int coba=3;

	do{
		printf("Login sebagai pelanggan\n");
		printf("Masukan id: ");	gets(id);
		printf("Masukan pw: "); gets(pw);

		FILE *acuan1=fopen("dataPelanggan.txt","rb");

		while( fread(&data2,sizeof(data2),1,acuan1)==1 ){
			if( (strcmp(data2.id,id)==0) && (strcmp(data2.pw,pw)==0) ){
				printf("\nBerhasil login sebagai Pelanggan\n");
				printf("Dengan akun: %s\n\n",data2.nama);
				*op=4;
			}
		}

		fclose(acuan1);

		if( (*op!=4) && (coba>0) ){
			printf("\nMasukan input dengan benar! sisa percobaan %d\n",--coba);
		}

	}while( (*op!=4) && (coba>0) );

}



void bossDashboard(int operasi,char *id,char *pw){
	int input1=0;
	do{

		do{
			printf("=========BOSS DASHBOARD=========\n");
			printf("1) List pendaftaran karyawan\n");
			printf("2) List daftar resmi karyawan\n");
			printf("3) Pecat karyawan\n");
			printf("4) Ubah ROLL karyawan\n");
			printf("5) Lihat riwayat pembelian\n");
			printf("6) Ubah identity(id) & pasword(pw) anda\n");
			printf("7) Lihat akun pelanggan & tutup akun pelanggan\n");
			printf("8) Chat toko\n");
			printf("9) Keluar\n");
			printf("Input: ");
			scanf("%d",&input1); getchar();
		}while( (input1<1) || (input1>9) );

		system("cls");

		switch(input1){
		case 1:
			listPendaftaranKaryawan();
			break;
		case 2:
			listDaftarResmiKaryawan();
			break;
		case 3:
			pecatKaryawan();
			break;
		case 4:
			ubahRollKaryawan();
			break;
		case 5:
			lihatRiwayatPembelian();
			break;
		case 6:
			ubahIdPwBoss(&id[0],&pw[0]);
			break;
		case 7:
			lihatAkunPelanggan();
			break;
		case 8:
			chatToko(operasi,&id[0],&pw[0]);
			break;
		case 9:

			break;
		}
	}while( (input1!=9) );
}

void karyawanGudangDashboard(int operasi,char *id,char *pw){
	int input1=0;

	do{

		do{
			printf("Karyawan Gudang Dashboard\n");
			printf("1) Masukan daftar barang\n");
			printf("2) Lihat daftar barang\n");
			printf("3) Hapus barang\n");
			printf("4) Lihat profil\n");
			printf("5) Tulis ulang profil\n");
			printf("6) Ubah identity(id) & pasword(pw)\n");
			printf("7) Chat toko\n");
			printf("8) Keluar\n");
			printf("Input: ");
			scanf("%d",&input1); getchar();
		}while( (input1<1) || (input1>8) );

		system("cls");

		switch(input1){
		case 1:
			masukanDaftarBarang();
			break;
		case 2:
			lihatDaftarBarang();
			break;
		case 3:
			// lihatDaftarBarang();
			hapusBarang();
			break;
		case 4:
			lihatProfilKaryawan(&id[0],&pw[0]);
			break;
		case 5:
			tulisUlangProfil(&id[0],&pw[0]);
			break;
		case 6:
			ubahIdPw(&id[0],&pw[0]);
			break;
		case 7:
			chatToko(operasi,&id[0],&pw[0]);			
			break;
		case 8:

			break;
		}

	}while( (input1!=8) );

}

void karyawanPengirimanDashboard(int operasi,char *id, char *pw){
	int input1=0;

	do{

		do{
			printf("Karyawan Pengiriman Dasboard\n");
			printf("1) Lihat barang yang perlu dikirim\n");
			printf("2) Lihat profil\n");
			printf("3) Tulis ulang profil\n");
			printf("4) Ubah identity(id) & pasword(pw)\n");
			printf("5) Chat toko\n");
			printf("6) Keluar\n");
			printf("Input: ");
			scanf("%d",&input1); getchar();
		}while( (input1<1) || (input1>6) );

		system("cls");

		switch(input1){
		case 1:
			barangYangPerluDikirim();

			break;
		case 2:
			lihatProfilKaryawan(&id[0],&pw[0]); //sama dengan kgudang

			break;
		case 3:
			tulisUlangProfil(&id[0],&pw[0]);

			break;
		case 4:
			ubahIdPw(&id[0],&pw[0]);
			break;
		case 5:
			chatToko(operasi,&id[0],&pw[0]);
			break;
		case 6:

			break;
		}

	}while( (input1!=6) );

}



void pelangganDashboard(int operasi,char *id,char *pw){
	int poinSaldo=0;
	char user[50]={};
	int input1=0;

	ambilDataPelanggan(&poinSaldo,&id[0],&pw[0],&user[0]);
	do{

		do{
			printf("             Pelanggan Dashboard            \n");
			printf("Akun anda(%s) memiliki saldo: Rp.%d\n",user,poinSaldo);
			printf("1) Topup\n");
			printf("2) Pesan barang\n");
			printf("3) Hapus pesanan di keranjang\n");
			printf("4) Lihat keranjang dan check out\n");
			printf("5) Ganti nama\n");
			printf("6) Ubah identity(id) & pasword(pw)\n");
			printf("7) Chat toko\n");
			printf("8) Keluar\n");
			printf("Input: ");
			scanf("%d",&input1); getchar();
		}while( (input1<1) || (input1>8) );

		system("cls");

		switch(input1){
		case 1:
			topup(&poinSaldo);
			break;
		case 2:

			pesanBarang();
			break;
		case 3:
			hapusPesananDiKeranjang();
			break;
		case 4:
			lihatKeranjangDanCheckout(&poinSaldo,&user[0]);
			break;
		case 5:
			gantiNama(&id[0],&pw[0],&user[0],&poinSaldo);
			break;
		case 6:
			gantiPwIdPelanggan(&id[0],&pw[0],&user[0],&poinSaldo);
			break;
		case 7:
			chatToko(operasi,&id[0],&pw[0]);
			break;
		case 8:
			simpanDataPelanggan(&poinSaldo,&id[0],&pw[0]);
			kosongkanKeranjang();
			break;
		}

	}while( (input1!=8) );

}

//-------------------------------------

void registerKaryawanDanPelanggan(){
	int input1;

	do{
		printf("Pilih menu\n");
		printf("1) IKUT RECRUITMENT KARYAWAN\n");
		printf("2) Registrasi akun pelanggan\n");
		printf("Masukan input: ");
		scanf("%d",&input1); getchar();
	}while( (input1<1) || (input1>2) );

	

	if(input1==1){
		FILE *acuan1=fopen("dataKaryawan.txt","ab");
		printf("Masukan nama anda : "); gets(data1.nama);
		printf("Pendidikan terakir: "); gets(data1.pendidikan);
		printf("Keahlian anda     : "); gets(data1.deskripsi);
		int pilihan=0;
		do{
			printf("Pilih JOB DESK karyawan\n");
			printf("1) Karyawan Gudang\n");
			printf("2) Karyawan Pengiriman\n");
			printf("Pilih input: "); 
			scanf("%d",&pilihan); getchar();
		}while( (pilihan<1) || (pilihan>2) );

		switch(pilihan){
		case 1:
			strcpy(data1.status,"PENDAFTAR karyawan gudang");
			break;
		case 2:
			strcpy(data1.status,"PENDAFTAR karyawan pengiriman");
			break;
		}
		printf("Lengkapi pendaftaran AKUN\n");
		printf("Masukan id: "); gets(data1.id);
		printf("Masukan pw: "); gets(data1.pw);
		printf("Akun   akan  aktif  ketika  berkas\n");
		printf("Pendaftaran telah di acc oleh Boss\n");
		printf("Berita kelulusan ada di announcement\n\n");

		fwrite(&data1,sizeof(data1),1,acuan1);
		fclose(acuan1);

	}else if(input1==2){
		printf("Pendaftaran Akun pelanggan\n");
		printf("Masukan nama anda: "); gets(data2.nama);
		printf("Masukan id: "); gets(data2.id);
		printf("Masukan pw: "); gets(data2.pw);
		data2.saldo=0;

		FILE *acuan1=fopen("dataPelanggan.txt","ab");
		fwrite(&data2,sizeof(data2),1,acuan1);
		fclose(acuan1);
	}
	
}


// void announcement(){
// 	printf("\n=========================NEWS/ANNOUNCEMENT=======================\n");
// 	char string[255];
// 	FILE *acuan1=fopen("announcement.txt","r");
// 	while( fgets(string,255,acuan1) != 0 ){
// 		printf("%s",string);
// 	}
// 	printf("\n");
// 	fclose(acuan1);
// }

void announcement() {


    printf("\n=========================NEWS/ANNOUNCEMENT=======================\n");
    char string[255];
    FILE *acuan1 = fopen("announcement.txt", "r");

    if (acuan1 == NULL) {
        printf("Error opening file.\n");
        return;
    }

    char lines[16][255];
    int lineCount = 0;

    while (fgets(string, 255, acuan1) != NULL) {
        if (lineCount < 16) {
            strcpy(lines[lineCount], string);
        } else {
            for (int i = 0; i < 15; i++)
                strcpy(lines[i], lines[i + 1]);
            strcpy(lines[15], string);
        }
        lineCount++;
    }

    for (int i = 15; i >= 0; i--)
        printf("%s", lines[i]);
        printf("================================================================\n");

    fclose(acuan1);
}

//-------------------------------------------------


void listPendaftaranKaryawan(){
	int var=0;

		FILE *acuan1=fopen("dataKaryawan.txt","rb");

		rewind(acuan1);
		while( fread(&data1,sizeof(data1),1,acuan1)==1){
			if( (strcmp(data1.status,"PENDAFTAR karyawan gudang")==0) || (strcmp(data1.status,"PENDAFTAR karyawan pengiriman")==0) ){
				printf("Nama      : %s\n",data1.nama);
				printf("Pendidikan: %s\n",data1.pendidikan);
				printf("Keahlian  : %s\n",data1.deskripsi);
				printf("status    : %s\n\n",data1.status);
				var=1;
			}
		}
		fclose(acuan1);

		if(var==0){

			printf("\nSaat ini tidak ada yang mendaftar\n\n");

		}else if(var==1){

			int pilihan=0;
			do{
			printf("1) Terima Karyawan\n");
			printf("2) Tolak Karyawan\n");
			printf("input: ");
			scanf("%d",&pilihan); getchar();
			}while( (pilihan<1) || (pilihan>2) );

			if 		(pilihan==1){
				char temp[50]={};

				char nama[50]={};
				char pendidikan[50]={};
				char deskripsi[50]={};
				char status[50]={};
				char id[50]={};
				char pw[50]={};

				int var1=0;
				// int jumlah;
				// printf("masukan jumlah karyawan yang ingin di terima: "); 
				// scanf("%d",&jumlah); getchar();

				// for(int z=1;z<=jumlah;z++){

					printf("\n Masukan nama yang ingin diterima: "); gets(temp);

					FILE *acuan2=fopen("dataKaryawan.txt","rb");
					FILE *acuan3=fopen("dataKaryawan2.txt","wb");

					while( (fread(&data1,sizeof(data1),1,acuan2)==1) ){
						if( (strcmp(data1.nama,temp)==0) ){
							var1=1;
						strcpy(nama,data1.nama);
						strcpy(pendidikan,data1.pendidikan);
						strcpy(deskripsi,data1.deskripsi);

						if( (strcmp(data1.status,"PENDAFTAR karyawan gudang")==0) ){
							strcpy(status,"Karyawan gudang");
						}else if( (strcmp(data1.status,"PENDAFTAR karyawan pengiriman")==0) ){
							strcpy(status,"Karyawan pengiriman");
						}

						strcpy(id,data1.id);
						strcpy(pw,data1.pw);

						}
					}
					rewind(acuan2);

					while( (fread(&data1,sizeof(data1),1,acuan2)==1) ){
						if( !(strcmp(data1.nama,temp)==0) ){
							fwrite(&data1,sizeof(data1),1,acuan3);
						}
					}

					fclose(acuan2);
					fclose(acuan3);
					remove("dataKaryawan.txt");
					rename("dataKaryawan2.txt","dataKaryawan.txt");

					if(var1==1){
						FILE *acuan4=fopen("dataKaryawan.txt","ab");

						strcpy(data1.nama,nama);
						strcpy(data1.pendidikan,pendidikan);
						strcpy(data1.deskripsi,deskripsi);
						strcpy(data1.status,status);
						strcpy(data1.id,id);
						strcpy(data1.pw,pw);

						fwrite(&data1,sizeof(data1),1,acuan4);

						fclose(acuan4);

						printf("\nBerkas pendaftaran diterima, %s telah menjadi %s\n\n",nama,status);
						FILE *ac2=fopen("announcement.txt","a");
						fprintf(ac2, "\nBerkas pendaftaran diterima, %s telah menjadi %s\n",nama,status );
						fclose(ac2);
					}else if(var1==0){
						printf("\nData tidak ditemukan, masukan input dengan benar\n\n");
					}

				// }
			}else if(pilihan==2){

				char temp[50]={};
				int var1=0;
				// int jumlah=0;
				// printf("Masukan jumlah karyawan yang ingin ditolak: "); scanf("%d",&jumlah); getchar();
				// for(int z=1;z<=jumlah;z++){

					printf("\n Masukan nama karyawan yang ingin ditolak: ");	gets(temp);

					FILE *acuan1=fopen("dataKaryawan.txt","rb");
					FILE *acuan2=fopen("dataKaryawan2.txt","wb");

					while( fread(&data1,sizeof(data1),1,acuan1)==1){
						if( !(strcmp(data1.nama,temp)==0) ){
							fwrite(&data1,sizeof(data1),1,acuan2);
							
						}
						if( (strcmp(data1.nama,temp)==0) ){
							var1=1;
							
						}

					}				

					fclose(acuan1); fclose(acuan2);
					remove("dataKaryawan.txt");
					rename("dataKaryawan2.txt","dataKaryawan.txt");

					if(var1==1){
						printf("\nBerkas pendaftaran %s telah ditolak\n\n",temp);
						FILE *ac2=fopen("announcement.txt","a");
						fprintf(ac2, "\nBerkas pendaftaran %s telah ditolak\n",temp);
						fclose(ac2);						
					}else if(var1==0){
						printf("\nData tidak ditemukan, masukan input dengan benar\n\n");
					}

				// }	
			}

		}
}

void listDaftarResmiKaryawan(){
	FILE *acuan1=fopen("dataKaryawan.txt","rb");
	int var1=0;
	while( fread(&data1,sizeof(data1),1,acuan1)==1){
		if( (strcmp(data1.status,"Karyawan gudang")==0) || (strcmp(data1.status,"Karyawan pengiriman")==0) ){
			printf("%d. Nama\t\t: %s\n",++var1,data1.nama);
			printf("Pendidikan\t: %s\n",data1.pendidikan);
			printf("Keahlian\t: %s\n",data1.deskripsi);
			printf("status\t\t: %s\n\n",data1.status);

		}
		
	}
	fclose(acuan1);

	if(var1==0){
		printf("\ntidak ada karyawan\n\n");
	}
}

void pecatKaryawan(){
	FILE *ac1=fopen("dataKaryawan.txt","rb");
	int var1=0;
	while( fread(&data1,sizeof(data1),1,ac1)==1){
		if( (strcmp(data1.status,"Karyawan gudang")==0) || (strcmp(data1.status,"Karyawan pengiriman")==0) ){
			printf("%d. Nama\t\t: %s\n",++var1,data1.nama);
			printf("Pendidikan\t: %s\n",data1.pendidikan);
			printf("Keahlian\t: %s\n",data1.deskripsi);
			printf("status\t\t: %s\n\n",data1.status);
		}
		
	}
	fclose(ac1);

	if(var1==0){
		printf("\ntidak ada karyawan\n\n");
	}else{

		char temp[50];
		int var2=0;
		printf("masukan nama karyawan yang ingin dipecat: ");
		gets(temp);

		FILE *acuan1=fopen("dataKaryawan.txt","rb");
		FILE *acuan2=fopen("dataKaryawan2.txt","wb");

		while( (fread(&data1,sizeof(data1),1,acuan1)==1) ){
			if( (strcmp(data1.nama,temp)==0) ){
				var2=1;
			}		
			if( !(strcmp(data1.nama,temp)==0) ){
				fwrite(&data1,sizeof(data1),1,acuan2);
			}
		}

		fclose(acuan1); fclose(acuan2);
		remove("dataKaryawan.txt");
		rename("dataKaryawan2.txt","dataKaryawan.txt");

		if(var2==1){
			printf("\n%s telah diberhentikan\n\n",temp);

			FILE *acuan3=fopen("announcement.txt","a");

			fprintf(acuan3, "\n%s telah diberhentihan statusnya sebagai karyawan\n",temp);
			fclose(acuan3);
		}else if(var2==0){
			printf("\nData tidak ditemukan, masukan input dengan benar\n\n");
		}

	}

}

void ubahRollKaryawan(){
	FILE *acuan1=fopen("dataKaryawan.txt","rb");
	int var1=0;
	while( fread(&data1,sizeof(data1),1,acuan1)==1){
		if( (strcmp(data1.status,"Karyawan gudang")==0) || (strcmp(data1.status,"Karyawan pengiriman")==0) ){
			printf("%d. Nama\t\t: %s\n",++var1,data1.nama);
			printf("Pendidikan\t: %s\n",data1.pendidikan);
			printf("Keahlian\t: %s\n",data1.deskripsi);
			printf("status\t\t: %s\n\n",data1.status);
		}
		
	}
	fclose(acuan1);

	if(var1==0){
		printf("\ntidak ada karyawan\n\n");
	}else{
			char temp[50];

				char nama[50]={};
				char pendidikan[50]={};
				char deskripsi[50]={};
				char status[50]={};
				char id[50]={};
				char pw[50]={};

				int option=0;


			printf("Roll untuk karyawan ada dua\n");
			printf("Anda dapat mengubah karyawan gudang menjadi karyawan pengiriman\n");
			printf("Ataupun mengubah karyawan pengiriman menjadi karyawan gudang\n\n");

			printf("Masukan nama yang ingin di ubah Rollnya: "); gets(temp);


			FILE *acuan1=fopen("dataKaryawan.txt","rb");
			FILE *acuan2=fopen("dataKaryawan2.txt","wb");

			while( fread(&data1,sizeof(data1),1,acuan1)==1 ){
				if( (strcmp(data1.nama,temp)==0) ){
					do{	
						printf("Ubah rolnya menjadi\n");
						printf("1. Karyawan gudang\n");
						printf("2. Karyawan Pengiriman\n");
						printf("input: "); scanf("%d",&option); getchar();
					}while( (option<1) || (option>2) );

					strcpy(nama,data1.nama);
					strcpy(pendidikan,data1.pendidikan);
					strcpy(deskripsi,data1.deskripsi);

					if(option==1){
						strcpy(status,"Karyawan gudang");
					}else if(option==2){
						strcpy(status,"Karyawan pengiriman");
					}
					strcpy(id,data1.id);
					strcpy(pw,data1.pw);
					
				}
			}

			rewind(acuan1);

			while( fread(&data1,sizeof(data1),1,acuan1)==1 ){
				if( !(strcmp(data1.nama,temp)==0) ){

					fwrite(&data1,sizeof(data1),1,acuan2);
					
				}
			}
			fclose(acuan1); fclose(acuan2);
			remove("dataKaryawan.txt");
			rename("dataKaryawan2.txt","dataKaryawan.txt");

			if(option>0){
				FILE *acuan3=fopen("dataKaryawan.txt","ab");
				strcpy(data1.nama,nama);
				strcpy(data1.pendidikan,pendidikan);
				strcpy(data1.deskripsi,deskripsi);
				strcpy(data1.status,status);
				strcpy(data1.id,id);
				strcpy(data1.pw,pw);
				fwrite(&data1,sizeof(data1),1,acuan3);
				fclose(acuan3);

				printf("\n%s telah diubah rollnya menjadi %s\n\n",nama,status);

				FILE *acuan4=fopen("announcement.txt","ab");
				fprintf(acuan4, "\n%s telah diubah rollnya menjadi %s\n",nama,status);
				fclose(acuan4);				
			}else if(option==0){
				printf("\nData tidak ditemukan, masukan input dengan benar\n\n");				
			}

	}

}

void lihatRiwayatPembelian(){
    FILE *acuan1= fopen("riwayatTransaksi.txt","rb");

    printf("\n========RIWAYAT TRANSAKSI=========\n");
    int n=0;
    while(fread(&data9,sizeof(data9),1,acuan1)==1){
        printf("pembelian ke-%d\n",n+1); 
        printf("nama\t\t: %s\n",data9.namaPemesan);
        printf("alamat\t\t: %s\n",data9.alamat);
        printf("total nominal\t: Rp.%d\n",data9.nominal);
        n++;
    }
    fclose(acuan1);
}


void ubahIdPwBoss(char *identitas,char *pasword){
	printf("masukan id baru: "); gets(identitas);
	printf("masukan pw baru: "); gets(pasword);

	FILE *acuan1=fopen("dataBoss.txt","wb");

	strcpy(data7.idBoss,identitas);
	strcpy(data7.pwBoss,pasword);
	fwrite(&data7,sizeof(data7),1,acuan1);

	fclose(acuan1);
}

void lihatAkunPelanggan(){
	int opsi=0;
	int jumlahAkun=0;
	FILE *acuan1=fopen("dataPelanggan.txt","rb");

	while(fread(&data2,sizeof(data2),1,acuan1)==1){
		printf("\n");
		printf("Nama pelanggan : %s\n",data2.nama);
		printf("Saldo Pelanggan: %d\n",data2.saldo);
		jumlahAkun++;
	}
	fclose(acuan1);

	if(jumlahAkun>0){
		do{
			printf("\n1) Tutup akun pelanggan\n");
			printf("2) Keluar\n");
			printf("input: "); scanf("%d",&opsi); getchar();
		}while( (opsi<1) || (opsi>2) );
	}else{
		printf("\nBelum ada pelanggan yang membuat akun\n");
	}



	if(opsi==1){
			char hps[50];
			int chek=0;

			int sOpsi=0;

			do{
				chek=0;
				system("cls");
				FILE *acuan2=fopen("dataPelanggan.txt","rb");

				while(fread(&data2,sizeof(data2),1,acuan2)==1){
					printf("\n");
					printf("Nama pelanggan : %s\n",data2.nama);
					printf("Saldo Pelanggan: %d\n",data2.saldo);
				}
				fclose(acuan2);

				printf("\nNama pelanggan yang ingin dihapus: "); gets(hps);

				FILE *acuan3=fopen("dataPelanggan.txt","rb");
				FILE *acuan4=fopen("dataPelanggan2.txt","wb");

				while( fread(&data2,sizeof(data2),1,acuan3)==1 ){
					if( !( strcmp(hps,data2.nama)==0 ) ){
						fwrite(&data2,sizeof(data2),1,acuan4);
					}
					if( strcmp(hps,data2.nama)==0 ){
						chek=1;
						jumlahAkun--;
					}
				}
				fclose(acuan3); fclose(acuan4);

				remove("dataPelanggan.txt");
				rename("dataPelanggan2.txt","dataPelanggan.txt");

				if(chek==1){
					printf("\nAkun pelanggan dengan nama %s telah ditutup\n",hps);
				}else{
					printf("\nData yang anda masukan tidak ada\n");
				}

				if(jumlahAkun==0){
					break;
				}

				do{
					printf("\n1) lakukan penghapusan lagi\n");
					printf("2) keluar\n"); 
					printf("Input: "); scanf("%d",&sOpsi); getchar();
				}while( (sOpsi<1) || (sOpsi>2) );
			}while(sOpsi==1);

	}

}



void masukanDaftarBarang(){
	int n,z;
	FILE *acuan1=fopen("daftarBarang.txt","ab");
	FILE *acuan3=fopen("announcement.txt","ab");

	printf("masukan jumlah barang yang ingin dimasukan: "); scanf("%d",&n); getchar();

	for(z=1;z<=n;z++){
		printf("\nno.%d\n",z);
		printf("masukan nama barang: "); gets(data3.nama);
		printf("Masukan harga      : Rp."); scanf("%d",&data3.harga); getchar();
		fwrite(&data3,sizeof(data3),1,acuan1);


		fprintf(acuan3, "\n%s dengan harga %d ditambahkan pada daftar barang\n",data3.nama,data3.harga);

	}
	fclose(acuan1); 		fclose(acuan3);

}

//=====================================================satu paket
void lihatDaftarBarang() {
    FILE *acuan1 = fopen("daftarBarang.txt", "rb");
    int z = 0;

    // Menghitung jumlah data dalam file
    while (fread(&data3, sizeof(data3), 1, acuan1) == 1) {
        z++;
    }

    rewind(acuan1);

    char temp[z][50];
    int hrg[z];

    z = 0;

    // Membaca dan menyimpan data dari file
    while (fread(&data3, sizeof(data3), 1, acuan1) == 1) {
        strcpy(temp[z], data3.nama);
        hrg[z] = data3.harga;
        z++;
    }

    fclose(acuan1);

    if(z==0){
    	printf("\nKaryawan gudang belum menetapkan barang\n\n");
    } else if(z>0){
    	int n = z;
    	bubbleSortBarang(z, temp, hrg);
    	z = 0;

    	printf("\nBerikut adalah daftar barang yang tersedia: \n");
    	printf("(format nama a-z)\n");
	    // Menampilkan data yang telah disimpan
	    while (z < n) {
	        printf("\nNo.%d\n", z + 1);
	        printf("Nama barang: %s\n", temp[z]);
	        printf("Harga      : %d\n", hrg[z]);
	        z++;
	    }

    }

}

void bubbleSortBarang(int n, char temp[][50], int hrg[]) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // Membandingkan nama barang secara ascending
            if (strcmp(temp[j], temp[j + 1]) > 0) {
                swapBarang(j, j + 1, temp, hrg);
            }

            // Jika nama barang sama, bandingkan harga secara ascending
            if (strcmp(temp[j], temp[j + 1]) == 0 && hrg[j] > hrg[j + 1]) {
                swapBarang(j, j + 1, temp, hrg);
            }
        }
    }
}

void swapBarang(int i, int j, char temp[][50], int hrg[]) {
    char tempNama[50];
    int tempHarga;

    // Swap nama barang
    strcpy(tempNama, temp[i]);
    strcpy(temp[i], temp[j]);
    strcpy(temp[j], tempNama);

    // Swap harga
    tempHarga = hrg[i];
    hrg[i] = hrg[j];
    hrg[j] = tempHarga;
}

//=====================================================

void hapusBarang(){

FILE *acuan1 = fopen("daftarBarang.txt", "rb");
    int z = 0;

    // Menghitung jumlah data dalam file
    while (fread(&data3, sizeof(data3), 1, acuan1) == 1) {
        z++;
    }

    rewind(acuan1);

    char temp[z][50];
    int hrg[z];

    z = 0;

    // Membaca dan menyimpan data dari file
    while (fread(&data3, sizeof(data3), 1, acuan1) == 1) {
        strcpy(temp[z], data3.nama);
        hrg[z] = data3.harga;
        z++;
    }

    fclose(acuan1);

    if(z==0){
    	printf("\nKaryawan gudang belum menetapkan barang\n\n");
    } else if(z>0){
    	int n = z;
    	bubbleSortBarang(z, temp, hrg);
    	z = 0;

    	printf("\nBerikut adalah daftar barang yang tersedia: \n");
    	printf("(format nama a-z dan harga kecil ke besar)\n");
	    // Menampilkan data yang telah disimpan
	    while (z < n) {
	        printf("\nNo.%d\n", z + 1);
	        printf("Nama barang: %s\n", temp[z]);
	        printf("Harga      : %d\n", hrg[z]);
	        z++;
	    }

    }



	if(z>0){
		char temp[50];
	int tampung;
	short option;
	int var1=0;
	int var2=0;
		FILE *acuan1=fopen("daftarBarang.txt","rb");

		while( fread(&data3,sizeof(data3),1,acuan1)==1 ){
			var1++;
		}

		fclose(acuan1);
	do{

		printf("Masukan nama barang yg akan dihapus: "); gets(temp);

		FILE *acuan1=fopen("daftarBarang.txt","rb");
		FILE *acuan2=fopen("daftarBarang2.txt","wb");
		var2=0;
		while( fread(&data3,sizeof(data3),1,acuan1)==1 ){
			if( !(strcmp(data3.nama,temp)==0) ){
				fwrite(&data3,sizeof(data3),1,acuan2);
			}
			if( (strcmp(data3.nama,temp)==0) ){
				tampung=data3.harga;
				var2=1;
			}
			
		}

		fclose(acuan1); fclose(acuan2);
		remove("daftarBarang.txt");
		rename("daftarBarang2.txt","daftarBarang.txt");

		if(var2==1){
			printf("\n%s dengan harga %d telah dihapus\n\n",temp,tampung);

			FILE *acuan3=fopen("announcement.txt","ab");
			fprintf(acuan3, "\n%s dengan harga %d telah dihapus dari daftar barang\n",temp,tampung);
			fclose(acuan3);
			--var1;
		}else if(var2==0){
			printf("\nData tidak ditemukan, masukan input dengan benar\n\n");	

		}

		if(var1==0){
			break;
		}

		do{

			printf("Lakukan penghapusan lagi\n");
			printf("1) hapus lagi\n");
			printf("2) cukup\n");
			printf("input: "); scanf("%d",&option); getchar();

		}while( (option<1) || (option>2) );
		system("cls");
		if(option==1){

			lihatDaftarBarang();
		}

	}while( option == 1 );
	}

}



void lihatProfilKaryawan(char *identitas,char *pasword){
	// printf("%s\n%s\n",identitas,pasword);
	FILE *acuan1=fopen("dataKaryawan.txt","rb");

	while( fread(&data1,sizeof(data1),1,acuan1)==1){
		if( (strcmp(identitas,data1.id)==0) && (strcmp(pasword,data1.pw)==0) ){
			printf("Nama\t\t: %s\n",data1.nama);
			printf("Pendidikan\t: %s\n",data1.pendidikan);
			printf("Keahlian\t: %s\n",data1.deskripsi);
			printf("Status\t\t: %s\n",data1.status);
			printf("Id\t\t: %s\n",data1.id);
			printf("Pw\t\t: %s\n\n",data1.pw);
			break;
		}
		
	}

	fclose(acuan1);
}


void tulisUlangProfil(char *identitas,char *pasword){
	char nama[50]={};
	char pendidikan[50]={};
	char deskripsi[50]={};
	char status[50]={};
	char id[50]={};
	char pw[50]={};

	FILE *acuan1=fopen("dataKaryawan.txt","rb");
	FILE *acuan2=fopen("dataKaryawan2.txt","wb");

	while( fread(&data1,sizeof(data1),1,acuan1)==1){
		if( (strcmp(identitas,data1.id)==0) && (strcmp(pasword,data1.pw)==0) ){
			strcpy(status,data1.status);
			strcpy(id,data1.id);
			strcpy(pw,data1.pw);
		}

		if( !((strcmp(identitas,data1.id)==0) && (strcmp(pasword,data1.pw)==0)) ){
			fwrite(&data1,sizeof(data1),1,acuan2);
		}
	}

	fclose(acuan1); fclose(acuan2);

	remove("dataKaryawan.txt");
	rename("dataKaryawan2.txt","dataKaryawan.txt");

	printf("\nLengkapi data dibawah\n");
	printf("Nama\t\t: "); gets(nama);
	printf("Pendidikan\t: "); gets(pendidikan);
	printf("Keahlian\t: "); gets(deskripsi);

	FILE *acuan3=fopen("dataKaryawan.txt","ab");

	strcpy(data1.nama,nama);
	strcpy(data1.pendidikan,pendidikan);
	strcpy(data1.deskripsi,deskripsi);
	strcpy(data1.status,status);
	strcpy(data1.id,id);
	strcpy(data1.pw,pw);

	fwrite(&data1,sizeof(data1),1,acuan3);

	fclose(acuan3);

	printf("\n\t\tBerhasil memperbarui profil\n");
	printf("\tNote: Status(Roll) hanya diganti oleh Boss\n");
	printf("Id/pw Bisa diganti di fitur Ubah identity(id) & pasword(pw)\n\n");

}



void ubahIdPw(char *identitas,char *pasword){
	char nama[50]={};
	char pendidikan[50]={};
	char deskripsi[50]={};
	char status[50]={};

	FILE *acuan1=fopen("dataKaryawan.txt","rb");
	FILE *acuan2=fopen("dataKaryawan2.txt","wb");

	while( fread(&data1,sizeof(data1),1,acuan1)==1){
		if( (strcmp(identitas,data1.id)==0) && (strcmp(pasword,data1.pw)==0) ){
			strcpy(nama,data1.nama);
			strcpy(pendidikan,data1.pendidikan);
			strcpy(deskripsi,data1.deskripsi);
			strcpy(status,data1.status);
		}

		if( !((strcmp(identitas,data1.id)==0) && (strcmp(pasword,data1.pw)==0)) ){
			fwrite(&data1,sizeof(data1),1,acuan2);
		}
	}

	fclose(acuan1); fclose(acuan2);

	remove("dataKaryawan.txt");
	rename("dataKaryawan2.txt","dataKaryawan.txt");

	printf("\nLengkapi data dibawah\n");
	printf("Identity(id)\t: "); gets(identitas);
	printf("pasword(pw)\t: "); gets(pasword);

	FILE *acuan3=fopen("dataKaryawan.txt","ab");

	strcpy(data1.nama,nama);
	strcpy(data1.pendidikan,pendidikan);
	strcpy(data1.deskripsi,deskripsi);
	strcpy(data1.status,status);
	strcpy(data1.id,identitas);
	strcpy(data1.pw,pasword);

	fwrite(&data1,sizeof(data1),1,acuan3);

	fclose(acuan3);

	printf("\n\tBerhasil memperbarui Id/Pw\n\n");

}



void barangYangPerluDikirim(){
	FILE *acuan1=fopen("perluDiKirim.txt","rb");
	int var1=0;

	while( fread(&data4,sizeof(data4),1,acuan1)==1){
		var1++;
	}

	rewind(acuan1);

	if(var1<=0){
		printf("\nTidak ada pengiriman untuk sekarang\n\n");
	}else{
		printf("\nAnda memiliki tugas untuk mengirim barang kepada\n");
		while( fread(&data4,sizeof(data4),1,acuan1)==1){
			printf("\nAtas nama: %s\n",data4.namaPemesan);
			printf("Alamat   : %s\n",data4.alamat);
			printf("nominal pembelian >> Rp.%d\n",data4.nominal);
		}

	}

	fclose(acuan1);

	if(var1>0){
		char pengosong[10]={};
		char temp[50]={};
		char tampung[50]={};

		int var2;
		do{
			printf("\n1) tandai barang yang sudah dikirim kepada penerima");
			printf("\n2) keluar");
			printf("\ninput: "); scanf("%d",&var2); getchar();
		}while( (var2<1) || (var2>2) );

		if(var2==1){
			int var3=2;
			do{
				strcpy(tampung,pengosong);
				printf("\nMasukan nama penerima: "); gets(temp);

				FILE *acuan2=fopen("perluDiKirim.txt","rb");
				FILE *acuan3=fopen("perluDiKirim2.txt","wb");


				while( fread(&data4,sizeof(data4),1,acuan2)==1){
					if( !(strcmp(temp,data4.namaPemesan)==0) ){
						fwrite(&data4,sizeof(data4),1,acuan3);
					}
					if( (strcmp(temp,data4.namaPemesan)==0) ){
						strcpy(tampung,data4.namaPemesan);
					}
				}

				fclose(acuan2); fclose(acuan3);
				remove("perluDiKirim.txt");
				rename("perluDiKirim2.txt","perluDiKirim.txt");

				if( strlen(tampung)>0 ){
					printf("\nPelanggan %s ditandai telah menerima pesanan\n\n",temp);					
				}else{
					printf("\nMaaf data nama tidak ditemukan, maukan input dengan sesuai!\n\n");
				}

				--var1;
				if(var1==0){
					printf("Kerja bagus, semua pengiriman telah diselesaikan\n\n");
					break;
				}

				do{
					printf("1) tandai lagi yang sudah dikirim\n");
					printf("2) keluar\n");
					printf("input: "); scanf("%d",&var3); getchar();
				}while((var3<1) || (var3>2));

				system("cls");

				if(var3==1){
					FILE *acuan1=fopen("perluDiKirim.txt","rb");
					int var1=0;
					printf("\nAnda memiliki tugas untuk mengirim barang kepada\n");

						while( fread(&data4,sizeof(data4),1,acuan1)==1){
							printf("\nAtas nama: %s\n",data4.namaPemesan);
							printf("Alamat   : %s\n",data4.alamat);
							printf("nominal pembelian >> Rp.%d\n",data4.nominal);
						}

					fclose(acuan1);
				}

			}while(var3==1);

		}

	}

}



void ambilDataPelanggan(int *ps, char *identitas, char *pasword, char *user){
	FILE *acuan1=fopen("dataPelanggan.txt","rb");

	while( fread(&data2,sizeof(data2),1,acuan1)==1 ){
		if( (strcmp(data2.id,identitas)==0) && (strcmp(data2.pw,pasword)==0) ){
			strcpy(user,data2.nama);
			*ps=data2.saldo;
			break;
		}
	}

	fclose(acuan1);
}


void topup(int *ps){
	printf("Masukan jumlah saldo yang ingin ditambah: Rp.");
	int tampung1=0; scanf("%d",&tampung1);

	*ps=*ps+tampung1;

	printf("\nAnda berhasil menambah saldo sebesar Rp.%d\n\n",tampung1);
}

void simpanDataPelanggan(int *ps, char *identitas, char *pasword){
	char nama[50]={};
	char id[50]={};
	char pw[50]={};

	FILE *acuan1=fopen("dataPelanggan.txt","rb");
	FILE *acuan2=fopen("dataPelanggan2.txt","wb");

	while( fread(&data2,sizeof(data2),1,acuan1)==1){
		if( (strcmp(identitas,data2.id) == 0) && (strcmp(pasword,data2.pw) == 0) ){
			strcpy(nama,data2.nama);
			strcpy(id,data2.id);
			strcpy(pw,data2.pw);
		}
		if( !((strcmp(identitas,data2.id) == 0) && (strcmp(pasword,data2.pw) == 0)) ){

			fwrite(&data2,sizeof(data2),1,acuan2);

		}
	}

	fclose(acuan1); fclose(acuan2);
	remove("dataPelanggan.txt");
	rename("dataPelanggan2.txt","dataPelanggan.txt");

	FILE *acuan3=fopen("dataPelanggan.txt","ab");

	strcpy(data2.nama,nama);
	data2.saldo=*ps;
	strcpy(data2.id,id);
	strcpy(data2.pw,pw);

	fwrite(&data2,sizeof(data2),1,acuan3);
	fclose(acuan3);

}	




void pesanBarang(){
	char namaBarang[50];
	int var1=0;
	int z=0;

	do{
		system("cls");
	    FILE *acuan1 = fopen("daftarBarang.txt", "rb");
	   	z = 0;

	    // Menghitung jumlah data dalam file
	    while (fread(&data3, sizeof(data3), 1, acuan1) == 1) {
	        z++;
	    }

	    rewind(acuan1);

	    char temp[z][50];
	    int hrg[z];

	    z = 0;

	    // Membaca dan menyimpan data dari file
	    while (fread(&data3, sizeof(data3), 1, acuan1) == 1) {
	        strcpy(temp[z], data3.nama);
	        hrg[z] = data3.harga;
	        z++;
	    }

	    fclose(acuan1);

	    if(z==0){
	    	printf("\nKaryawan gudang belum menetapkan barang\n\n");
	    } else if(z>0){
	    	int n = z;
	    	bubbleSortBarang(z, temp, hrg);
	    	z = 0;

	    	printf("\nBerikut adalah daftar barang yang tersedia: \n");
	    	printf("(format nama a-z dan harga kecil ke besar)\n");
		    // Menampilkan data yang telah disimpan
		    while (z < n) {
		        printf("\nNo.%d\n", z + 1);
		        printf("Nama barang: %s\n", temp[z]);
		        printf("Harga      : %d\n", hrg[z]);
		        z++;
		    }

			FILE *acuan1=fopen("daftarBarang.txt","rb");
			FILE *acuan2=fopen("daftarKeranjang.txt","ab");

			printf("\nNama barang yang ingin dipesan: ");
			gets(namaBarang);

			while( fread(&data3,sizeof(data3),1,acuan1)==1){
				if( strcmp(namaBarang,data3.nama)==0 ){
					printf("\n%s(Rp.%d) telah ditambah ke daftar keranjag\n\n",data3.nama,data3.harga);
					fwrite(&data3,sizeof(data3),1,acuan2);
				}
			}

			fclose(acuan1); fclose(acuan2);

			do{
				printf("1) pesan lagi\n");
				printf("2) keluar\n");
				printf("input: ");
				scanf("%d",&var1); getchar();
			}while( (var1<1) || (var1>2) );
		    
	    }

	}while(var1==1);

	if(var1==2){
		system("cls");
	}

}




void hapusPesananDiKeranjang(){
	 printf("\n===========KERANJANG ANDA============\n");

	FILE *acuan1=fopen("daftarKeranjang.txt","rb");
	int z=0;
	while( fread(&data3,sizeof(data3),1,acuan1)==1){
		printf("\nPesanan ke-%d",++z);
		printf("\nNama barang: %s",data3.nama);
		printf("\nHarga      : %d\n",data3.harga);
	}
	fclose(acuan1);

	if(z<=0){
		printf("\nAnda tidak memesan apapun\n\n");
	}else{
		int var1=0;
		do{

			printf("\nIngin menghapus?\n");
			printf("1) ya\n");
			printf("2) tidak\n");
			printf("Input: ");
			scanf("%d",&var1); getchar();
	 
		}while( (var1<1) || (var1>2) );

		if( var1 == 1 ){
			char temp1[50];

			int var2=0;

			do{

				FILE *acuan2=fopen("daftarKeranjang.txt", "rb");
				FILE *acuan3=fopen("daftarKeranjang2.txt", "wb");

				printf("\nTulis nama yang ingin dihapus: "); gets(temp1);

				while( fread(&data3,sizeof(data3),1,acuan2)==1 ){
					if( ( strcmp(temp1,data3.nama)==0 ) ){
						printf("\n%s(Rp.%d) telah dihapus dari daftar keranjag\n\n",data3.nama,data3.harga);
					}
					if( !( strcmp(temp1,data3.nama)==0 ) ){
						fwrite(&data3,sizeof(data3),1,acuan3);
					}

				}

				fclose(acuan2); fclose(acuan3);
				remove("daftarKeranjang.txt");
				rename("daftarKeranjang2.txt","daftarKeranjang.txt");
				--z;
				if(z==0){
					break;
				}


				do{

					printf("Ingin menghapus lagi?\n");
					printf("1) ya\n");
					printf("2) tidak\n");
					printf("Input: ");
					scanf("%d",&var2); getchar();
		 
				}while( (var2<1) || (var2>2) );

				if(var2==1){
					system("cls");
					 printf("\n===========KERANJANG ANDA============\n");

					FILE *acuan1=fopen("daftarKeranjang.txt","rb");
					int z=0;
					while( fread(&data3,sizeof(data3),1,acuan1)==1){
						printf("\nPesanan ke-%d",++z);
						printf("\nNama barang: %s",data3.nama);
						printf("\nHarga      : %d\n",data3.harga);
					}
					fclose(acuan1);
				}

			}while( var2 == 1);

			if( var2==2 ){
				system("cls");
			}
		}

		if( var1==2 ){
			system("cls");
		}

	}

}




void lihatKeranjangDanCheckout(int *saldo, char *user){
	printf("\n===========KERANJANG ANDA============\n");
	int totalHarga=0;
	FILE *acuan1=fopen("daftarKeranjang.txt","rb");
	int z=0;
	while( fread(&data3,sizeof(data3),1,acuan1)==1){
		printf("\nPesanan ke-%d",++z);
		printf("\nNama barang: %s",data3.nama);
		printf("\nHarga      : %d\n",data3.harga);
		totalHarga=totalHarga+data3.harga;
	}
	fclose(acuan1);

	if(z<=0){
		printf("\nAnda tidak memesan apapun\n\n");
	}else{

		if(*saldo>=totalHarga){
			int var1=0;


			printf("\nsaldo anda: Rp.%d\n",*saldo);
			printf("TotalHarga: Rp.%d\n",totalHarga);
			printf("           ________________- \n");
			printf("            Rp.%d",*saldo-totalHarga);
			printf("\nSaldo anda cukup untuk melakukan Check out\n");
			do{
				printf("1) Check out\n");
				printf("2) keluar\n");
				printf("Input: ");
				scanf("%d",&var1); getchar();
			}while ( (var1<1) || (var1>2) );

			if(var1==1){
				*saldo=*saldo-totalHarga;

				FILE *acuan1=fopen("perluDikirim.txt","ab");
				FILE *acuan2=fopen("riwayatTransaksi.txt","ab");
				strcpy(data4.namaPemesan,user);
				data4.nominal=totalHarga;
				printf("\nMasukan alamat tujuan pengiriman\n");
				printf("Input Alamat: "); gets(data4.alamat);
				fwrite(&data4,sizeof(data4),1,acuan1);
				fwrite(&data4,sizeof(data4),1,acuan2);

				fclose(acuan1); fclose(acuan2);
				system("cls");
				printf("\nTerimakasih telah melakukan Check out\n");
				printf("Barang akan segera kami kirim\n\n");

				kosongkanKeranjang();

			}

		}else{
			printf("saldo anda: Rp.%d\n",*saldo);
			printf("TotalHarga: Rp.%d\n",totalHarga);
			printf("\nMaaf saldo anda tidak cukup untuk melakukan Check out\n");
			printf("           Lakukan topup terlebih dahulu\n\n");

			printf("Tekan apapun untuk melanjutkan..."); getchar();
			printf("\n");
		}

	}

}




void kosongkanKeranjang(){
        remove("daftarKeranjang.txt");           //hapus semua data tapi nanti lu bikin ulang
        FILE *acuan;
        acuan=fopen("daftarKeranjang.txt","wb");  //bikin ulang
        fclose(acuan);
}





void gantiNama(char *identitas, char *pasword, char *user, int *saldo){
	printf("\nTusli nama baru: "); gets(user);

	FILE *acuan1=fopen("dataPelanggan.txt","rb");
	FILE *acuan2=fopen("dataPelanggan2.txt","wb");

	while( fread(&data2,sizeof(data2),1,acuan1)==1 ){
		if( !((strcmp(data2.id,identitas)==0) && (strcmp(data2.pw,pasword)==0)) ){
			fwrite(&data2,sizeof(data2),1,acuan2);
		}
	}

	fclose(acuan1); fclose(acuan2);
	remove("dataPelanggan.txt");
	rename("dataPelanggan2.txt","dataPelanggan.txt");

	FILE *acuan3=fopen("dataPelanggan.txt","ab");

	strcpy(data2.nama,user);
	data2.saldo=*saldo;
	strcpy(data2.id,identitas);
	strcpy(data2.pw,pasword);

	fwrite(&data2,sizeof(data2),1,acuan3);
	fclose(acuan3);

	printf("\nBerhasil mengganti nama menjadi %s\n\n",user);

}




void gantiPwIdPelanggan(char *identitas, char *pasword, char *user, int *saldo){

	FILE *acuan1=fopen("dataPelanggan.txt","rb");
	FILE *acuan2=fopen("dataPelanggan2.txt","wb");

	while( fread(&data2,sizeof(data2),1,acuan1)==1 ){
		if( !((strcmp(data2.id,identitas)==0) && (strcmp(data2.pw,pasword)==0)) ){
			fwrite(&data2,sizeof(data2),1,acuan2);
		}
	}

	fclose(acuan1); fclose(acuan2);
	remove("dataPelanggan.txt");
	rename("dataPelanggan2.txt","dataPelanggan.txt");

	printf("Update id&pw baru\n");
	printf("Masuakn Id: "); gets(identitas);
	printf("Masukan Pw: "); gets(pasword);

	FILE *acuan3=fopen("dataPelanggan.txt","ab");

	strcpy(data2.nama,user);
	data2.saldo=*saldo;
	strcpy(data2.id,identitas);
	strcpy(data2.pw,pasword);

	fwrite(&data2,sizeof(data2),1,acuan3);
	fclose(acuan3);

	printf("\nBerhasil mengubah id dan pasword\n\n");

}



void chatToko(int op,char *identitas,char *pasword){

	///////////////////////////////////////////////////////	BUG FIX
    char str[255];					// klw g pake ini nanti file yg kosong, akan diisi elemen aneh
    int hitung=0;
	FILE *p1 = fopen("chatToko.txt","r");

	FILE *p2 = fopen("chatToko.txt","a");

	while( fgets(str,255,p1)!=0 ){
		hitung++;
	}

	if(hitung<16){
		for(int z=0 ;z<17 ;z++){
			fprintf(p2, "\n");
		}
	}

	fclose(p1);
	fclose(p2);

	////////////////////////////////////////////////////////
	char string[255];
	int var1=0;
	char tulis[255];

	do{

    printf("\n=================CHAT TOKO=================\n\n");

    FILE *acuan1 = fopen("chatToko.txt", "r");

    if (acuan1 == 0) {
        printf("Error opening file.\n");
        return;
    }

    char lines[15][255];
    int lineCount = 0;

    
    while (fgets(string, 255, acuan1) != 0) {
        if (lineCount < 15) {
            strcpy(lines[lineCount], string);
        } else {
            for (int i = 0; i < 14; i++)
                strcpy(lines[i], lines[i + 1]);
            strcpy(lines[14], string);
        }
        lineCount++;
    }


    for (int i = 0; i < 15; i++)
        printf("%s", lines[i]);

    printf("\n");
    fclose(acuan1);


	    var1=0;

	    do{
	    	printf("\n==============\n");
	    	printf("1) Tulis\n");
	    	printf("2) Keluar\n");
	    	printf("Input: ");
	    	scanf("%d",&var1); getchar();
	    }while( (var1<1) || (var1>2) );

	    if(var1==1){

	    	if(op==1){
	    		printf("\ntulis pesan: "); gets(tulis);

	    		FILE *ac3=fopen("chatToko.txt","a");
	    		fprintf(ac3, "\nBoss: %s\n",tulis);
	    		fclose(ac3);

	    	}else if(op==2){
	    		printf("\ntulis pesan: "); gets(tulis);

	    		FILE *acu4=fopen("dataKaryawan.txt","rb");

	    		while( fread(&data1,sizeof(data1),1,acu4)==1){
	    			if( (strcmp(identitas,data1.id)==0) && (strcmp(pasword,data1.pw)==0) ){

	    				break;
	    			}
	    		}
	    		

	    		FILE *ac4=fopen("chatToko.txt","a");
	    		fprintf(ac4, "\nKaryawan gudang(%s): %s\n",data1.nama,tulis);
	    		fclose(ac4); fclose(acu4);

	    	}else if(op==3){
	    		printf("\ntulis pesan: "); gets(tulis);

	    		FILE *acu5=fopen("dataKaryawan.txt","rb");

	    		while( fread(&data1,sizeof(data1),1,acu5)==1){
	    			if( (strcmp(identitas,data1.id)==0) && (strcmp(pasword,data1.pw)==0) ){

	    				break;
	    			}
	    		}
	    		

	    		FILE *ac5=fopen("chatToko.txt","a");
	    		fprintf(ac5, "\nKaryawan pengiriman(%s): %s\n",data1.nama,tulis);
	    		fclose(ac5); fclose(acu5);

	    	}else if(op==4){
	    		printf("\ntulis pesan: "); gets(tulis);

	    		FILE *acu6=fopen("dataPelanggan.txt","rb");

	    		while( fread(&data2,sizeof(data2),1,acu6)==1){
	    			if( (strcmp(identitas,data2.id)==0) && (strcmp(pasword,data2.pw)==0) ){

	    				break;
	    			}	    			
	    		}

	    		FILE *ac6=fopen("chatToko.txt","a");
	    		fprintf(ac6, "\nPelanggan(%s): %s\n",data2.nama,tulis);
	    		fclose(ac6); fclose(acu6);

	    	}

	    }

	    system("cls");

	}while(var1!=2);
    
}


void buatFile(){
	//NOTE: void yg ini sebenernya tambahan, 
	//saya pake compailer posix 13.1.0 (2023) 
	//compailer ini jika melakukan read pada file yg belum dibuat sama sekali, dia akan menganggap file 
	//file tersebut ada, dan file tersebut masih kosong, sehingga tidak terjadi masalah

	//lalu saya mencoba program saya pada teman saya yang berbeda compailer, dia memiliki suatu anomali
	//dimana jika file blm dibuat, dan kita melakukan read pada file yg blm dibuat program akan break/ berhenti

	//maka dari itu saya membuat void tambahan dimana ketika program pertama kali dibuka 
	//program akan membuat semua file. sehingga semua compailer yang lawas dan yg paling update bisa slg run


	int var1=0;									
	FILE *acuan1=fopen("announcement.txt","rb");
	if(acuan1==0){
		// printf("tes\n");
		var1=1;
	}
	fclose(acuan1);

	if(var1==1){
			FILE *acuan2=fopen("announcement.txt","ab");
			fclose(acuan2);
	///////////////////////////////////////////////////////	
    char str[255];
    int hitung=0;
	FILE *p1 = fopen("announcement.txt","r");

	FILE *p2 = fopen("announcement.txt","a");

	while( fgets(str,255,p1)!=0 ){
		hitung++;
	}

	if(hitung<16){
		for(int z=0 ;z<17 ;z++){
			fprintf(p2, "\n");
		}
	}
	fclose(p1);
	fclose(p2);
	////////////////////////////////////////////////////////

			FILE *acuan3=fopen("chatToko.txt","ab");
			fclose(acuan3);
			FILE *acuan4=fopen("daftarBarang.txt","ab");
			fclose(acuan4);
			FILE *acuan5=fopen("daftarKeranjang.txt","ab");
			fclose(acuan5);
			FILE *acuan6=fopen("dataKaryawan.txt","ab");
			fclose(acuan6);
			FILE *acuan7=fopen("dataPelanggan.txt","ab");
			fclose(acuan7);
			FILE *acuan8=fopen("perluDiKirim.txt","ab");
			fclose(acuan8);
			FILE *acuan9=fopen("riwayatTransaksi.txt","ab");
			fclose(acuan9);
	}

}
