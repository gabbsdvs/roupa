#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VENDAS 1000
#define MAX_ITENS 100

typedef struct {
    char data[11]; // formato: dd/mm/aaaa
    int codigo;
    char nome[100];
    char marca[30];
    int quantidade;
    float precoUnitario;
    float total;
} Venda;

Venda vendas[MAX_VENDAS];
int totalVendas = 0;

void salvarArquivo() {
    FILE *f = fopen("loja_roupa.txt", "w");
    if (!f) {
        printf("Erro ao abrir o arquivo!\n");
        return;
    }
    for (int i = 0; i < totalVendas; i++) {
        fprintf(f, "%s %d %s %s %d %.2f %.2f\n", vendas[i].data, vendas[i].codigo, vendas[i].nome,
                vendas[i].marca, vendas[i].quantidade, vendas[i].precoUnitario, vendas[i].total);
    }
    fclose(f);
}

float calcularTotal(int quantidade, float precoUnitario) {
    float total = quantidade * precoUnitario;
    if (quantidade >= 3)
        total *= 0.9; // 10% de desconto
    return total;
}

void registrarVenda() {
    Venda v;
    printf("Data da venda (dd/mm/aaaa): ");
    scanf("%s", v.data);
    printf("Codigo do item: ");
    scanf("%d", &v.codigo);
    printf("Nome do item: ");
    scanf("%s", v.nome);
    fgets(v.nome, sizeof(v.nome), stdin);


    int opcaoMarca;
    
printf("Escolha a marca do item:\n");
printf("1 - Nike\n");
printf("2 - Adidas\n");
printf("3 - Puma\n");
printf("4 - Lacoste\n");
printf("5 - Oakley\n");
printf("6 - Dior\n");
printf("7 - Hering\n");
printf("8 - Prada\n");
printf("Digite um dos numeros acima\n");
scanf("%d", &opcaoMarca);

switch(opcaoMarca) {
    case 1:
        strcpy(v.marca, "Nike");
        break;
    case 2:
        strcpy(v.marca, "Adidas");
        break;
    case 3:
        strcpy(v.marca, "Puma");
        break;
    case 4:
        strcpy(v.marca, "Lacoste");
        break;
        
    case 5:
        strcpy(v.marca, "Oakley");
        break;
    case 6:
        strcpy(v.marca, "Dior");
        break;
    case 7:
        strcpy(v.marca, "Hering");
        break;
    case 8:
        strcpy(v.marca, "Prada");
        break;
    default:
        strcpy(v.marca, "Desconhecida");
        printf("Opcao invalida. Marca registrada como 'Desconhecida'.\n");
        break;
}
    printf("Quantidade: ");
    scanf("%d", &v.quantidade);
    printf("Preco unitario: ");
    scanf("%f", &v.precoUnitario);
    v.total = calcularTotal(v.quantidade, v.precoUnitario);
    vendas[totalVendas++] = v;
    printf("Total da venda: R$ %.2f\n", v.total);
    salvarArquivo();
}

void listarVendasPorData(char data[11]) {
    Venda temp[MAX_VENDAS];
    int count = 0;

    for (int i = 0; i < totalVendas; i++) {
        if (strcmp(vendas[i].data, data) == 0) {
            temp[count++] = vendas[i];
        }
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (temp[j].total < temp[j + 1].total) {
                Venda aux = temp[j];
                temp[j] = temp[j + 1];
                temp[j + 1] = aux;
            }
        }
    }

    printf("\nVendas do dia %s (ordem decrescente de valor):\n", data);
    for (int i = 0; i < count; i++) {
        printf("Item: %s | Marca: %s | Qtd: %d | Total: R$ %.2f\n",
               temp[i].nome, temp[i].marca, temp[i].quantidade, temp[i].total);
    }
    if (count == 0) {
        printf("Nenhuma venda registrada nesta data.\n");
    }
}

void faturamentoBruto(char data[11]) {
    float total = 0;
    int encontrou = 0;
    for (int i = 0; i < totalVendas; i++) {
        if (strcmp(vendas[i].data, data) == 0) {
            total += vendas[i].total;
            encontrou = 1;
        }
    }
    if (encontrou) {
        printf("Faturamento bruto do dia %s: R$ %.2f\n", data, total);
    } else {
        printf("Nenhuma venda registrada nesta data.\n");
    }
}

void totalClientes(char data[11]) {
    int count = 0;
    for (int i = 0; i < totalVendas; i++) {
        if (strcmp(vendas[i].data, data) == 0)
            count++;
    }
    if (count > 0) {
        printf("Total de clientes do dia %s: %d\n", data, count);
    } else {
        printf("Nenhum cliente registrado nesta data.\n");
    }
}

void itemMaisEMenosVendido(char data[11]) {
    typedef struct {
        char nome[100];
        int quantidade;
    } ItemContagem;

    ItemContagem contagens[MAX_ITENS];
    int numItens = 0;

    for (int i = 0; i < totalVendas; i++) {
        if (strcmp(vendas[i].data, data) == 0) {
            int encontrado = 0;
            for (int j = 0; j < numItens; j++) {
                if (strcmp(contagens[j].nome, vendas[i].nome) == 0) {
                    contagens[j].quantidade += vendas[i].quantidade;
                    encontrado = 1;
                    break;
                }
            }
            if (!encontrado) {
                strcpy(contagens[numItens].nome, vendas[i].nome);
                contagens[numItens].quantidade = vendas[i].quantidade;
                numItens++;
            }
        }
    }

    if (numItens == 0) {
        printf("Nenhuma venda nesta data.\n");
        return;
    }

    int max = 0, min = 0;
    for (int i = 1; i < numItens; i++) {
        if (contagens[i].quantidade > contagens[max].quantidade)
            max = i;
        if (contagens[i].quantidade < contagens[min].quantidade)
            min = i;
    }
    printf("Item mais vendido: %s (%d unidades)\n", contagens[max].nome, contagens[max].quantidade);
    printf("Item menos vendido: %s (%d unidades)\n", contagens[min].nome, contagens[min].quantidade);
}

void menu() {
    int opc;
    char data[11];
    do {
        printf("\n--- MENU ---\n");
        printf("1. Registrar nova venda\n");
        printf("2. Listar vendas de um dia (ordem decrescente)\n");
        printf("3. Ver faturamento bruto de um dia\n");
        printf("4. Ver total de clientes de um dia\n");
        printf("5. Item mais e menos vendido de um dia\n");
        printf("0. Sair\n");
        printf("Escolha: ");
        scanf("%d", &opc);

        switch (opc) {
            case 1:
                registrarVenda();
                break;
            case 2:
                printf("Informe a data (dd/mm/aaaa): ");
                scanf("%s", data);
                listarVendasPorData(data);
                break;
            case 3:
                printf("Informe a data (dd/mm/aaaa): ");
                scanf("%s", data);
                faturamentoBruto(data);
                break;
            case 4:
                printf("Informe a data (dd/mm/aaaa): ");
                scanf("%s", data);
                totalClientes(data);
                break;
            case 5:
                printf("Informe a data (dd/mm/aaaa): ");
                scanf("%s", data);
                itemMaisEMenosVendido(data);
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opc != 0);
}

int main() {
    printf("Sistema de vendas - Loja de Roupas\n");
    menu();
    return 0;
}
