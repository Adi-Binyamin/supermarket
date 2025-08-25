#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "FileHelper.h"
#include "General.h"


int	 writeStringToFile(const char* str, FILE* fp, const char* msg)
{
	int length = (int)strlen(str);
	length++;
	if (!writeIntToFile(length, fp, msg))
		return 0;

	if (!writeCharsToFile(str, length, fp, msg))
		return 0;


	return 1;
}

int	 writeCharsToFile(const char* arr, int size, FILE* fp, const char* msg)
{
	if (fwrite(arr, sizeof(char), size, fp) != size)
	{
		puts(msg);
		return 0;
	}
	return 1;

}

int	 writeIntToFile(int val, FILE* fp, const char* msg)
{
	if (fwrite(&val, sizeof(int), 1, fp) != 1)
	{
		puts(msg);
		return 0;
	}
	return 1;
}

int writeFloatToFile(float val, FILE* fp, const char* msg)
{
	if (fwrite(&val, sizeof(float), 1, fp) != 1)
	{
		puts(msg);
		return 0;
	}
	return 1;
}

char* readStringFromFile(FILE* fp, const char* msg)
{
	char* str;
	int length;
	if (!readIntFromFile(&length, fp, msg))
		return NULL;
	str = (char*)malloc((length) * sizeof(char));
	if (!str)
	{
		puts(msg);
		return NULL;
	}
	if (fread(str, sizeof(char), length, fp) != length)
	{
		free(str);
		puts(msg);
		return NULL;
	}
	return str;
}

int readFixSizeStrFromFile(char* arr, FILE* fp, const char* msg)
{
	int len;
	if (!readIntFromFile(&len, fp, msg))
		return 0;

	if (!readCharsFromFile(arr, len, fp, msg))
		return 0;

	return 1;
}

int	 readCharsFromFile(char* arr, int length, FILE* fp, const char* msg)
{
	if (fread(arr, sizeof(char), length, fp) != length)
	{
		puts(msg);
		return 0;
	}
	return 1;
}

int	  readIntFromFile(int* pVal, FILE* fp, const char* msg)
{
	if (fread(pVal, sizeof(int), 1, fp) != 1)
	{
		puts(msg);
		return 0;
	}
	return 1;

}

int readFloatFromFile(float* val, FILE* fp, const char* msg)
{
	if (fread(val, sizeof(float), 1, fp) != 1)
	{
		puts(msg);
		return 0;
	}
	return 1;
}


char* readDynStringFromTextFile(FILE* fp)
{
	char temp[MAX_STR_LEN];
	myGets(temp, sizeof(temp), fp);
	return getDynStr(temp);
}
int writeBrcodeData(const Product* pProduct,FILE* fp) {
	int len = (int)strlen(pProduct->name);
	BYTE barcodeData[4] = {0};
	barcodeData[0] = ((pProduct->barcode[2])- '0') << 4 | ((pProduct->barcode[3]) - '0');
	barcodeData[1] = ((pProduct->barcode[4]) - '0') << 4 | ((pProduct->barcode[5]) - '0');
	barcodeData[2] = ((pProduct->barcode[6]) - '0') << 4 | ((int)(pProduct->type)) << 2 | len >> 2;
	barcodeData[3] = ((len) & 0x3) << 6;
	if (fwrite(&barcodeData, sizeof(BYTE), 4, fp) != 4)return 0;
	if (fwrite(pProduct->name, sizeof(char), len, fp) != len)return 0;
	return 1;
}

int writeAmountAndPriceData(const Product* pProduct, FILE* fp) {
	BYTE amountAndPriceData[3] = {0};
	int cent = calculateNumberAndCent(pProduct->price);
	int wholePart = (int)pProduct->price;
	amountAndPriceData[0] = pProduct->count;
	amountAndPriceData[1] = cent << 1 | wholePart>>8;
	amountAndPriceData[2] = wholePart;
	if (fwrite(&amountAndPriceData, sizeof(BYTE), 3, fp) != 3)return 0;
	return 1;
}
int writeDateData(const Product* pProduct, FILE* fp) {
	BYTE dateData[2] = { 0 };
	dateData[0] = (pProduct->expiryDate.day << 3) | (pProduct->expiryDate.month >> 1);
	dateData[1] = (((pProduct->expiryDate.month) & 0x1) << 7) | (((pProduct->expiryDate.year - MIN_YEAR) & 0x7) << 4);
	if (fwrite(&dateData, sizeof(BYTE), 2, fp) != 2)return 0;
	return 1;
}
int writeProductsCountAndSuperName(const SuperMarket *pMarket, FILE* fp) {
	int len = (int)strlen(pMarket->name);
	BYTE productsCountNameData[2] = { 0 };
	productsCountNameData[0] = pMarket->productCount >> 2;
	productsCountNameData[1] = pMarket->productCount << 6 | len;
	if (fwrite(&productsCountNameData, sizeof(BYTE), 2, fp) != 2)return 0;
	if (fwrite(pMarket->name, sizeof(char), len, fp) != len)return 0;
	return 1;
}

int readBarcodeAndNameLen(Product* pProduct, FILE* fp) {
	BYTE barcodeData[4];
	if (fread(&barcodeData, sizeof(BYTE), 4, fp) != 4)return 0;
	int typeIndext = ((barcodeData[2] >> 2) & 0x3);
	getBarcodeType(pProduct, typeIndext);
	pProduct->barcode[2] = ((barcodeData[0] >> 4) & 0xf) + '0';
	pProduct->barcode[3] = ((barcodeData[0]) & 0xf) + '0';
	pProduct->barcode[4] = ((barcodeData[1] >> 4) & 0xf) + '0';
	pProduct->barcode[5] = ((barcodeData[1]) & 0xf) + '0';
	pProduct->barcode[6] = ((barcodeData[2] >> 4) & 0xf) + '0';
	pProduct->barcode[BARCODE_LENGTH] = '\0';
	int len = (((barcodeData[2]) & 0x3) << 2) | (((barcodeData[3]) >> 6) & 0x3);
	if (fread(pProduct->name, sizeof(char), len, fp) != len)
	{
		free(pProduct->name);
		return 0;
	}
	pProduct->name[len] = '\0';
	pProduct->type = (eProductType)typeIndext;
	return 1;
}

int readAmountAndPrice(Product* pProduct, FILE* fp) {
	BYTE amountData[3];
	if (fread(&amountData, sizeof(BYTE), 3, fp) != 3)return 0;
	pProduct->count = amountData[0];
	int cent = amountData[1] >> 1;
	int wholeNum = (((amountData[1]) & 0x1) << 8) | amountData[2];
	pProduct->price = (float)(wholeNum + cent / 100);
	return 1;
}
int readDate(Product* pProduct, FILE* fp) {
	BYTE amountData[2];
	if (fread(&amountData, sizeof(BYTE), 2, fp) != 2)return 0;
	pProduct->expiryDate.day = (amountData[0] >> 3)&0x1f;
	pProduct->expiryDate.month = ((amountData[0] & 0x7) << 1) | ((amountData[1] >> 7) & 0x1);
	pProduct->expiryDate.year = ((amountData[1] >> 4) & 0x7)+ MIN_YEAR;
	return 1;
}
int readProductsCountAndSuperName(SuperMarket* pMarket, FILE* fp) {
	BYTE amountData[2];
	if (fread(&amountData, sizeof(BYTE), 2, fp) != 2)return 0;
	pMarket->productCount = amountData[0] << 2 | ((amountData[1] >> 6) & 0x3);
	int len = amountData[1] & 0x3f;
	pMarket->name = (char*)calloc(len + 1, sizeof(char));
	if (!pMarket->name)return 0;
	if (fread(pMarket->name, sizeof(char), len, fp) != len) {
		free(pMarket->name);
		return 0;
	}
	return 1;
}
