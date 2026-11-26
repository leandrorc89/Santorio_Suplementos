#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <limits>
using namespace std;
// Estruturas para representar produtos e vendas//
struct Produto { int codigo; string nome; double precoNormal, precoPromocional; int estoque; };
struct Venda { string produto; int quantidade; double precoBase, descontoTotal, total; };

double obterPreco(const Produto& p) {
    return (p.precoPromocional > 0 && p.precoPromocional < p.precoNormal)
        ? p.precoPromocional : p.precoNormal;
}

int localizarProduto(const vector<Produto>& ps, int codigo) {
    for (int i=0; i<(int)ps.size(); ++i) if(ps[i].codigo==codigo) return i;
    return -1;
}
// Função para listar produtos cadastrados//
void listarProdutos(const vector<Produto>& ps) {
    cout<<fixed<<setprecision(2)<<"\n===== ESTOQUE SANTORIO SUPLEMENTOS =====\n";
    for(const auto& p:ps) cout<<"\nCodigo: "<<p.codigo<<"\nProduto: "<<p.nome
      <<"\nPreco normal: R$ "<<p.precoNormal<<"\nPreco promocional: R$ "<<p.precoPromocional
      <<"\nPreco aplicado: R$ "<<obterPreco(p)<<"\nEstoque Santorio: "<<p.estoque<<"\n";
}
// Função para registrar uma venda//
void registrarVenda(vector<Produto>& ps, vector<Venda>& vs, bool desconto) {
    char continuar;
    vector<Venda> carrinhoTemporario;
    vector<pair<int, int>> itensModificados;

    cout << "\n===== NOVO CARRINHO DE COMPRAS =====\n";

    do {
        int codigo, qtd; double pct = 0;
        cout << "\nCodigo do produto (ou 0 para encerrar carrinho): ";
        if(!(cin >> codigo)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Entrada invalida.\n";
            continue;
        }
        if (codigo == 0) break;

        int i = localizarProduto(ps, codigo);
        if(i < 0) {
            cout << "Produto nao encontrado.\n";
            continue;
        }

        cout << "Produto: " << ps[i].nome << "\nEstoque disponivel: " << ps[i].estoque << "\nQuantidade desejada: ";
        if(!(cin >> qtd) || qtd <= 0) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Quantidade invalida.\n";
            continue;
        }

        int qtdJaNoCarrinho = 0;
        for(const auto& mod : itensModificados) {
            if(mod.first == i) qtdJaNoCarrinho += mod.second;
        }

        if(qtd + qtdJaNoCarrinho > ps[i].estoque) {
            cout << "Estoque insuficiente para essa quantidade total (ja adicionados no carrinho: " << qtdJaNoCarrinho << ").\n";
            continue;
        }

        if(desconto){
            cout << "Desconto percentual para este item (0 a 100): ";
            if(!(cin >> pct) || pct < 0 || pct > 100) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Desconto invalido. Usando %0.\n";
                pct = 0;
            }
        }

        double base = obterPreco(ps[i]), descUnit = base * pct / 100.0;
        double descTotal = descUnit * qtd, totalItem = (base - descUnit) * qtd;

        carrinhoTemporario.push_back({ps[i].nome, qtd, base, descTotal, totalItem});
        itensModificados.push_back({i, qtd});

        cout << "-> Item adicionado com sucesso ao carrinho!\n";
        cout << "Deseja adicionar mais um produto neste carrinho? (s/n): ";
        cin >> continuar;

    } while(continuar == 's' || continuar == 'S');

    if(carrinhoTemporario.empty()) {
        cout << "Nenhum produto foi adicionado ao carrinho. Venda cancelada.\n";
        return;
    }

    double totalGeralCompra = 0;
    cout << fixed << setprecision(2) << "\n===== RESUMO DA COMPRA (CARRINHO) =====\n";
    for(size_t j = 0; j < carrinhoTemporario.size(); ++j) {
        cout << "\nItem " << (j + 1) << ": " << carrinhoTemporario[j].produto
             << "\nQtd: " << carrinhoTemporario[j].quantidade
             << " | Subtotal: R$ " << carrinhoTemporario[j].total << "\n";
        totalGeralCompra += carrinhoTemporario[j].total;
    }

    cout << "\n----------------------------------------\n";
    cout << "TOTAL GERAL DA COMPRA: R$ " << totalGeralCompra << "\n";
    cout << "----------------------------------------\n";

    for(size_t j = 0; j < carrinhoTemporario.size(); ++j) {
        int idxProduto = itensModificados[j].first;
        int qtdVendida = itensModificados[j].second;
        ps[idxProduto].estoque -= qtdVendida;
        vs.push_back(carrinhoTemporario[j]);
    }

    cout << "Venda finalizada e estoque atualizado com sucesso!\n";
}
// Função para repor estoque de um produto//
void reporEstoque(vector<Produto>& ps) {
    int codigo, qtd; cout << "\nCodigo do produto: ";
    if(!(cin >> codigo)){cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Entrada invalida.\n"; return;}
    int i = localizarProduto(ps, codigo); if(i < 0){cout << "Produto nao encontrado.\n"; return;}
    cout << "Produto: " << ps[i].nome << "\nQuantidade para adicionar: ";
    if(!(cin >> qtd) || qtd <= 0){cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Quantidade invalida.\n"; return;}
    ps[i].estoque += qtd; cout << "Estoque atualizado: " << ps[i].estoque << "\n";
}
// Função para gerar relatório de vendas//
void relatorioVendas(const vector<Venda>& vs) {
    if(vs.empty()){cout << "\nNenhuma venda registrada.\n"; return;}
    double faturamento = 0, descontos = 0; int unidades = 0;
    cout << fixed << setprecision(2) << "\n===== RELATORIO DE VENDAS =====\n";
    for(const auto& v : vs){cout << "\nProduto: " << v.produto << "\nQuantidade: " << v.quantidade
      << "\nPreco base: R$ " << v.precoBase << "\nDesconto total: R$ " << v.descontoTotal
      << "\nTotal: R$ " << v.total << "\n"; faturamento += v.total; descontos += v.descontoTotal; unidades += v.quantidade;}
    cout << "\nVendas registradas (itens): " << vs.size() << "\nUnidades vendidas: " << unidades
      << "\nDescontos concedidos: R$ " << descontos << "\nFaturamento total: R$ " << faturamento << "\n";
}
// Função para listar produtos com estoque baixo//
void estoqueBaixo(const vector<Produto>& ps) {
    int limite; cout << "Estoque igual ou abaixo de: ";
    if(!(cin >> limite) || limite < 0){cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); cout << "Limite invalido.\n"; return;}
    bool achou = false; for(const auto& p : ps) if(p.estoque <= limite){cout << "\n" << p.codigo << " | " << p.nome << " | Estoque: " << p.estoque << "\n"; achou = true;}
    if(!achou) cout << "Nenhum produto dentro desse limite.\n";
}
//Listando produtos cadastrados e inicializando vetor de vendas//
int main(){
    vector<Produto> produtos={
    {1, "DARK BAR (UNIDADE) - Flocos com Chocolate Chips", 17.90, 13.90, 11},
    {2, "Omega 3 Max Titanium 90caps", 89.90, 59.90, 1},
    {3, "Omega 3 Adaptogen 60caps", 89.90, 59.90, 1},
    {4, "Omega 3 Dux 120caps", 159.90, 114.90, 1},
    {5, "Omega 3 UnderLabz 120caps", 159.90, 109.90, 1},
    {6, "Hit Protein 900g - Doce de Leite", 159.90, 109.90, 4},
    {7, "Hit Protein 900g - Chocomaltine", 159.90, 109.90, 3},
    {8, "Hit Protein 900g - Original", 159.90, 109.90, 4},
    {9, "Hit Protein 900g - Cookies", 159.90, 109.90, 3},
    {10, "Hit Protein 900g - Chocolate", 159.90, 109.90, 4},
    {11, "Hit Protein 900g - Morango", 159.90, 109.90, 5},
    {12, "Hit Protein 900g - Baunilha", 159.90, 109.90, 5},
    {13, "Insane Mad 350g - Ponche de Frutas", 169.90, 129.90, 2},
    {14, "Insane Ghost 350g - Ponche de Frutas", 169.90, 129.90, 2},
    {15, "Creatine Black Skull 300g - Laranja", 79.90, 49.90, 1},
    {16, "Creatine Black Skull 300g - Limão", 79.90, 49.90, 1},
    {17, "Chef Juice 900g - Salada de Frutas", 179.90, 129.90, 1},
    {18, "Chef Juice 900g - Framboesa", 179.90, 129.90, 1},
    {19, "Chef Juice 900g - Laranja Vermelha", 179.90, 129.90, 1},
    {20, "SMARSH Marshmallow Bar (UNIDADE) - Caramelo Salgado", 14.90, 7.90, 21},
    {21, "SMARSH Marshmallow Bar (UNIDADE) - Chocolate Quente", 14.90, 7.90, 9},
    {22, "SMARSH Marshmallow Bar (UNIDADE) - Pink Lemonade", 14.90, 7.90, 11},
    {23, "SMARSH Marshmallow Bar (UNIDADE) - Frappuccino", 14.90, 7.90, 9},
    {24, "Super Coffee Caffeine Army 220g - Língua de Gato", 179.90, 124.90, 1},
    {25, "Super Coffee Caffeine Army 220g - Doce de leite", 179.90, 124.90, 1},
    {26, "La Fajor - Creme de Avelã", 17.90, 11.49, 26},
    {27, "La Fajor - Cookies N' Cream", 17.90, 11.49, 43},
    {28, "La Fajor - Brigadeiro", 17.90, 11.49, 42},
    {29, "Lô Ganexa 450g - Creme de avelã", 49.90, 34.90, 0},
    {30, "Lô Ganexa 450g - Doce de leite", 49.90, 34.90, 10},
    {31, "Lô Ganexa 450g - Chocolate branco", 49.90, 34.90, 10},
    {32, "Lô Ganexa 450g - Leitinho", 49.90, 34.90, 1},
    {33, "Lô Ganexa 450g - Chocolate Crocante", 49.90, 34.90, 9},
    {34, "Lô Ganexa 450g - Caramelo e Flor de Sal", 49.90, 34.90, 2},
    {35, "Lô Ganexa 450g - Cookies", 49.90, 34.90, 7},
    {36, "Lô Ganexa 450g - Brigadeiro", 49.90, 34.90, 8},
    {37, "Lô Ganexa 450g - Leitinho Black", 49.90, 34.90, 8},
    {38, "Cookies 50g Lô Ganexa - Biscoito de cacau com gotas sabor chocolate meio amargo", 17.90, 11.49, 12},
    {39, "Cookies 50g Lô Ganexa - Biscoito de baunilha com gotas de chocolate meio amargo", 17.90, 11.49, 12},
    {40, "Garrafa Max 500ml - Amarelo", 14.90, 9.90, 5},
    {41, "Garrafa Max 500ml - Azul", 14.90, 9.90, 3},
    {42, "Garrafa Max 500ml - Azul claro", 14.90, 9.90, 4},
    {43, "Garrafa Max 500ml - Laranja", 14.90, 9.90, 5},
    {44, "Garrafa Max 500ml - Preto", 14.90, 9.90, 1},
    {45, "Garrafa Max 500ml - Vermelho", 14.90, 9.90, 2},
    {46, "Garrafa Max 500ml - Roxo", 14.90, 9.90, 3},
    {47, "Garrafa Max 500ml - Transparente", 14.90, 9.90, 1},
    {48, "Garrafa Max 500ml - Verde", 14.90, 9.90, 1},
    {49, "Garrafa Max 500ml - Pink", 14.90, 9.90, 1},
    {50, "Garrafa Max 500ml - Verde Limão", 14.90, 9.90, 2},
    {51, "Nutrata Whey Grego (Unidade) - Morango e Chantilly", 8.90, 5.90, 14},
    {52, "Nutrata Whey Grego (Unidade) - Beijinho", 8.90, 5.90, 2},
    {53, "Nutrata Whey Grego (Unidade) - Brigadeiro", 8.90, 5.90, 4},
    {54, "Nutrata Whey Grego (Unidade) - Torta de limão", 8.90, 5.90, 0},
    {55, "Nutrata Whey Grego (Unidade) - Cookies & Cream", 8.90, 5.90, 5},
    {56, "Nutrata Whey Grego (Unidade) - Mousse de Maracujá", 8.90, 5.90, 6},
    {57, "Tasty Biscuit - Chocolate ao Leite", 32.90, 22.90, 16},
    {58, "Tasty Biscuit - Chocolate Branco", 32.90, 22.90, 16},
    {59, "Sachê Beef Protein - Shark - Melancia com Limão", 14.90, 9.90, 4},
    {60, "Sachê Beef Protein - Shark - Frutas Tropicais", 14.90, 9.90, 3},
    {61, "Doce de Leite Zero La Ganexa", 59.90, 34.90, 27},
    {62, "Arginina 100% Pura Adaptogen - 100g", 69.90, 44.90, 1},
    {63, "Suspiro da La Ganexa - Tradicional", 14.90, 9.90, 0},
    {64, "Suspiro da La Ganexa - Caramelo", 14.90, 9.90, 0},
    {65, "Nutrata Havanna Dulce de Leche Zero (Unidade) - Dulce de leche", 14.90, 7.09, 19},
    {66, "Shark Crush (Unidade) - Brigadeiro", 13.90, 7.09, 8},
    {67, "Shark Crush (Unidade) - Marshmallow", 13.90, 7.09, 4},
    {68, "Xagadinho -La Ganexa - Pizza", 14.90, 9.90, 72},
    {69, "Xagadinho -La Ganexa - Cebola e Salsa", 14.90, 9.90, 31},
    {70, "Panic 10g (Dose) - Maçã Verde", 14.90, 9.90, 32},
    {71, "Charge Nutrata (Unidade) - Charge", 14.90, 7.19, 83},
    {72, "Charge Nutrata (Unidade) - Charge Dark", 14.90, 7.19, 70},
    {73, "L-G (L-Glutamina) 300 g", 89.90, 69.90, 0},
    {74, "Gold Standard 100% Whey 900g - Cookies and Cream", 479.90, 319.90, 1},
    {75, "Brigadeiro de Colher La Ganexa", 79.90, 36.90, 64},
    {76, "Isolate Juice Protein 900g - Manga & Laranja", 199.90, 134.90, 0},
    {77, "Isolate Juice Protein 900g - Abacaxi & Coco", 199.90, 134.90, 1},
    {78, "Isolate Juice Protein 900g - Morango & Kiwi", 199.90, 134.90, 2},
    {79, "Isolate Juice Protein 900g - Goiaba", 199.90, 134.90, 1},
    {80, "Isolate Juice Protein 900g - Maracujá", 199.90, 134.90, 1},
    {81, "Vitapoli Shark Pro - Polivitamínico", 79.90, 49.90, 2},
    {82, "Creatina Hardcore - Integralmedica (350g) - Morango", 79.90, 49.90, 1},
    {83, "Best Whey Bar (Unidade) - Chocolate Crocante", 14.90, 7.49, 10},
    {84, "ISO Triple Zero Whey Protein Isolate 900g - Chocolate", 319.90, 239.90, 1},
    {85, "Mass Titanium 17500 3Kg - Morango", 115.90, 99.90, 3},
    {86, "Mass Titanium 17500 3Kg - Baunilha", 115.90, 99.90, 0},
    {87, "Mass Titanium 17500 3Kg - Vitamina de Frutas", 115.90, 99.90, 0},
    {88, "Mass Titanium 17500 3Kg - Chocolate", 115.90, 99.90, 2},
    {89, "Power Protein Bar (Unidade)", 14.90, 8.90, 8},
    {90, "Protein Crisp Bar (Unidade) - Brownie de Chocolate", 13.90, 7.09, 155},
    {91, "Protein Crisp Bar (Unidade) - Trufa de Avelã", 13.90, 7.09, 137},
    {92, "Protein Crisp Bar (Unidade) - Cookies and Cream", 13.90, 7.09, 120},
    {93, "Protein Crisp Bar (Unidade) - Leite em pó com creme de avelã", 13.90, 7.09, 26},
    {94, "Protein Crisp Bar (Unidade) - Duo Crunch", 13.90, 7.09, 170},
    {95, "Protein Crisp Bar (Unidade) - Creme de Coco", 13.90, 7.09, 60},
    {96, "Protein Crisp Bar (Unidade) - Ovomaltine", 13.90, 7.09, 10},
    {97, "Bendu Crisp Wafer (Unidade) - Pistache", 119.90, 9.33, 18},
    {98, "Bendu Crisp Wafer (Unidade) - Malte Chocolate", 119.90, 9.33, 12},
    {99, "Bendu Crisp Wafer (Unidade) - Cookies'n Cream", 119.90, 9.33, 12},
    {100, "Bendu Crisp Wafer (Unidade) - Dark Chocolate", 119.90, 9.33, 12},
    {101, "Power Protein Crisp (Unidade) - Banoffee", 114.90, 8.90, 12},
    {102, "Power Protein Crisp (Unidade) - Capuccino", 114.90, 8.90, 24},
    {103, "Nutrata Bacio di Latte Pistacchio Protein Bar (Unidade) - Pistache com sabor de chocolate branco", 14.90, 8.33, 18},
    {104, "Nutrata Havanna Protein Bar (unidade) - Brownie de chocolate e Dulce de leche", 14.90, 8.33, 0},
    {105, "Nutrata Havanna Protein Bar (unidade) - Dulce de leche", 14.90, 8.33, 0},
    {106, "Bendu Soft Bar (Unidade) - Leite em pó", 13.90, 8.49, 30},
    {107, "Bendu Soft Bar (Unidade) - Dark Chocolate", 13.90, 8.49, 6},
    {108, "Bendu Soft Bar (Unidade) - Chocolate Belga", 13.90, 8.49, 6},
    {109, "Bendu Soft Bar (Unidade) - Cookies e Cream", 13.90, 8.49, 12},
    {110, "Tasty Weifer (Unidade) - Chocolate com avelã", 18.90, 11.49, 31},
    {111, "Tasty Weifer (Unidade) - Avelã", 18.90, 11.49, 168},
    {112, "Tasty Weifer (Unidade) - Torta de limão", 18.90, 11.49, 9},
    {113, "Tasty Weifer (Unidade) - Iogurte de morango", 18.90, 11.49, 11},
    {114, "Tasty Weifer (Unidade) - Chocolate Belga", 18.90, 11.49, 27},
    {115, "Tasty Weifer (Unidade) - Cookies & Cream", 18.90, 11.49, 34},
    {116, "Tasty Weifer (Unidade) - Peanut Butter", 18.90, 11.49, 33},
    {117, "Alfajor Dr. Peanut (Unidade) - Doce de leite", 16.90, 8.90, 3},
    {118, "Alfajor Dr. Peanut (Unidade) - Avelã", 16.90, 8.90, 2},
    {119, "Alfajor Dr. Peanut (Unidade) - Leite em pó", 16.90, 8.90, 3},
    {120, "Alfajor Dr. Peanut (Unidade) - Cookies e Cream", 16.90, 8.90, 4},
    {121, "Bendu Sublime (Unidade) - Avelã", 14.90, 6.90, 20},
    {122, "Bendu Sublime (Unidade) - Cookies'n Cream", 14.90, 6.90, 74},
    {123, "Bendu Sublime (Unidade) - Baunilha", 14.90, 6.90, 49},
    {124, "Bendu Sublime (Unidade) - Pistache", 14.90, 6.90, 8},
    {125, "Bendu Sublime (Unidade) - Doce de leite", 14.90, 6.90, 49},
    {126, "Crispy Protein Shark Pro - Churrasco", 14.90, 9.90, 26},
    {127, "Crispy Protein Shark Pro - Salsa e Cebola", 14.90, 9.90, 59},
    {128, "Crispy Protein Shark Pro - Requeijão", 14.90, 9.90, 17},
    {129, "Doce de Leite Havanna Tradicional - 420g", 79.90, 59.90, 2},
    {130, "Havanna Dulce de Leche Zero - 420g", 79.90, 59.90, 2},
    {131, "Rampage Primal Pre Workout - Under Labz (300g) - Blueberry com Framboesa", 109.90, 84.90, 1},
    {132, "Rampage Primal Pre Workout - Under Labz (300g) - Limão", 109.90, 84.90, 0},
    {133, "Rampage Primal Pre Workout - Under Labz (300g) - Melancia com Limão", 109.90, 84.90, 1},
    {134, "100% My Whey - Shake de Baunilha", 149.90, 104.90, 3},
    {135, "100% My Whey - Shake de Morango", 149.90, 104.90, 1},
    {136, "100% My Whey - Shake de Chocolate", 149.90, 104.90, 3},
    {137, "100% Whey Max Titanium 900g - Banoffee", 129.90, 109.90, 2},
    {138, "100% Whey Max Titanium 900g - Brownie", 129.90, 109.90, 0},
    {139, "Beef Protein Crush 900g - Morango com Kiwi", 159.90, 129.90, 0},
    {140, "Beef Protein Crush 900g - Pêssego E Manga", 159.90, 129.90, 1},
    {141, "Whey Protein Isolado DUX 900g - Chocolate Branco", 399.90, 299.90, 0},
    {142, "Whey Protein Isolado DUX 900g - Doce de leite", 399.90, 299.90, 0},
    {143, "Isolate Protein New Millen 900g - Maçã verde", 159.90, 124.90, 0},
    {144, "Isolate Protein New Millen 900g - Orange Juice", 159.90, 124.90, 0},
    {145, "Isolate Protein New Millen 900g - Abacaxi com Hortelã", 159.90, 124.90, 0},
    {146, "Isolate Protein New Millen 900g - Pêssego e Manga", 159.90, 124.90, 0},
    {147, "Dr. Peanut Doctor Wafer - Doce de leite", 114.90, 89.90, 12},
    {148, "Dr. Peanut Doctor Wafer - Cookies e Cream", 114.90, 89.90, 10},
    {149, "Dr. Peanut Doctor Wafer - Avelã", 114.90, 89.90, 11},
    {150, "Whey 100% HD - Black Skull - Pistache", 114.90, 84.90, 0},
    {151, "Creatina Max Titanium Creapure® - 250g", 144.90, 104.90, 0},
    {152, "Cafeína Adaptogen Science - 90 Cápsulas", 79.90, 44.90, 0},
    {153, "Oxydrol Darkness (120 Cápsulas)", 94.90, 74.90, 1},
    {154, "Creatine Turbo Black Skull 150g - Limão", 69.90, 44.90, 0},
    {155, "Creatine Turbo Black Skull 150g - Laranja", 69.90, 44.90, 0},
    {156, "Creatine Turbo Black Skull 150g - Uva", 69.90, 44.90, 1},
    {157, "Sachê Whey 100% Pure - Integralmedica (Unidade) - Cookies e Cream", 18.90, 9.90, 8},
    {158, "Sachê Whey 100% Pure - Integralmedica (Unidade) - Baunilha", 18.90, 9.90, 8},
    {159, "Sachê Whey 100% Pure - Integralmedica (Unidade) - Gelato di Latte", 18.90, 9.90, 6},
    {160, "Sachê Whey 100% Pure - Integralmedica (Unidade) - Chocolate", 18.90, 9.90, 8},
    {161, "Hórus Elite - Max Titanium 390g - Red Explosion", 119.90, 99.90, 3},
    {162, "Hórus Elite - Max Titanium 390g - Pink Boost", 119.90, 99.90, 4},
    {163, "Hórus Elite - Max Titanium 390g - Orange Nitro", 119.90, 99.90, 1},
    {164, "Ágide Pré-Workout 300g - Pineappe & Mango", 119.90, 89.90, 1},
    {165, "Ágide Pré-Workout 300g - Abacaxi com Hortelã", 119.90, 89.90, 0},
    {166, "Ágide Pré-Workout 300g - Açaí com guaraná", 119.90, 89.90, 1},
    {167, "Ágide Pré-Workout 300g - Limão", 119.90, 89.90, 1},
    {168, "Tremor Pré-Workout - Adaptogen 240g - Morango", 99.90, 74.90, 1},
    {169, "Tremor Pré-Workout - Adaptogen 240g - Tangerina", 99.90, 74.90, 1},
    {170, "Tremor Pré-Workout - Adaptogen 240g - Uva", 99.90, 74.90, 2},
    {171, "Sachê Tasty Whey - Adaptogen - Original", 18.90, 9.90, 36},
    {172, "Sachê Tasty Whey - Adaptogen - Banoffee", 18.90, 9.90, 7},
    {173, "Sachê Tasty Whey - Adaptogen - Sorvete de Baunilha", 18.90, 9.90, 24},
    {174, "Sachê Tasty Whey - Adaptogen - Morango", 18.90, 9.90, 20},
    {175, "Sachê Tasty Whey - Adaptogen - Chocolate suíço", 18.90, 9.90, 18},
    {176, "Sachê Tasty Whey - Adaptogen - Doce de leite", 18.90, 9.90, 24},
    {177, "Sachê Tasty Whey - Adaptogen - Cookies & Cream", 18.90, 9.90, 22},
    {178, "Sachê Best Whey Bob's - Milk Shake de Morango - Milk Shake de Morango", 17.90, 9.90, 91},
    {179, "FCKNG Booster - Ecstasy Energy 600g - Pink Limonade", 129.90, 99.90, 0},
    {180, "FCKNG Booster - Ecstasy Energy 600g - Psycho Red", 129.90, 99.90, 1},
    {181, "FCKNG Booster - Ecstasy Energy 600g - Maçã verde", 129.90, 99.90, 1},
    {182, "Pré-Treino Horus 150g - Frutas vermelhas", 69.90, 34.90, 5},
    {183, "Psycholabz 300g - Laranja", 119.90, 94.90, 1},
    {184, "Ávora Vulcan 300g - Spicy Melon", 109.90, 79.90, 0},
    {185, "Over Kill Pré-Workout 200g - Maçã Verde", 119.90, 89.90, 0},
    {186, "Over Kill Pré-Workout 200g - Limonada Suíça", 119.90, 89.90, 1},
    {187, "Creatina Max Titanium 7Belo Special Edition - Framboesa (300g)", 99.90, 49.90, 5},
    {188, "Creatina Dux 600g", 139.90, 99.90, 0},
    {189, "PRIME - Integralmélica - Vermelho sangue", 125.90, 94.90, 3},
    {190, "Whey Protein Chef - Morango com Chantilly", 214.90, 169.90, 1},
    {191, "Monster Energy 473ml - Tradicional Zero Açúcar", 14.90, 10.80, 0},
    {192, "Monster Energy 473ml - Pipeline Punch", 14.90, 10.80, 0},
    {193, "Monster Energy 473ml - Mango Loco", 14.90, 10.80, 1},
    {194, "Monster Energy 473ml - Khaotic", 14.90, 10.80, 2},
    {195, "Crack Rumble - Demons Lab (Unidade ) - Popping Candy", 9.90, 5.49, 20},
    {196, "Psichotic Dragon - Demons Lab (Unidade) - Frutas vermelhas", 9.90, 5.49, 30},
    {197, "Insane Original - Demons Lab (Unidade) - Ponche de frutas", 9.90, 5.49, 9},
    {198, "Bendu Paçoca - Sabor Cookie de Chocolate", 74.90, 52.90, 0},
    {199, "Crash Protein Psicopaths (Caixa com 12und) - Cookies e Cream", 109.90, 74.90, 24},
    {200, "Crash Protein Psicopaths (Caixa com 12und) - Ganache de Chocolate", 109.90, 74.90, 11},
    {201, "Crash Protein Psicopaths (Caixa com 12und) - Chocolate com Amendoim", 109.90, 74.90, 12},
    {202, "2 Hot Max Titanium - Limão", 89.90, 64.90, 0},
    {203, "2 Hot Max Titanium - Guaraná com Açaí", 89.90, 64.90, 0},
    {204, "2 Hot Max Titanium - Abacaxi com hortelã", 89.90, 64.90, 1},
    {205, "Red Bull 250ml - Maçã", 13.90, 8.90, 0},
    {206, "Red Bull 250ml - Nectarina", 13.90, 8.90, 0},
    {207, "Red Bull 250ml - Morango & Pêssego", 13.90, 8.90, 0},
    {208, "Red Bull 250ml - Tropical", 13.90, 8.90, 1},
    {209, "Red Bull 250ml - Melancia", 13.90, 8.90, 2},
    {210, "Red Bull 250ml - Maracujá & Melão", 13.90, 8.90, 5},
    {211, "Red Bull 250ml - Tradicional SugarFree", 13.90, 8.90, 4},
    {212, "Red Bull 250ml - Tradicional", 13.90, 8.90, 0},
    {213, "Red Bull 250ml - Cereja & Frutas Silvestres", 13.90, 8.90, 1},
    {214, "Super Coffee Caffeine Army 380g - Língua de Gato", 239.90, 179.90, 0},
    {215, "Super Coffee Caffeine Army 380g - Doce de leite", 239.90, 179.90, 0},
    {216, "Super Coffee Caffeine Army 380g - Choconilla", 239.90, 179.90, 3},
    {217, "Super Coffee Caffeine Army 380g - Lajotinha", 239.90, 179.90, 1},
    {218, "Super Coffee Caffeine Army 380g - Vanilla Latte", 239.90, 179.90, 3},
    {219, "Super Coffee Caffeine Army 380g - Creme de Avelã", 239.90, 179.90, 2},
    {220, "100% Whey 900g - Chocolate", 129.90, 129.90, 2},
    {221, "100% Whey 900g - Baunilha", 129.90, 129.90, 0},
    {222, "100% Whey 900g - Cookies e Cream", 129.90, 129.90, 0},
    {223, "100% Whey 900g - Morango", 129.90, 129.90, 5},
    {224, "100% Whey 900g - Chocolate Maltado", 129.90, 129.90, 0},
    {225, "100% Whey 900g - Pistache com chocolate branco", 129.90, 129.90, 0},
    {226, "Top Whey 3W 900g - Baunilha", 179.90, 184.90, 1},
    {227, "Top Whey 3W 900g - Morango", 179.90, 184.90, 1},
    {228, "Top Whey 3W 900g - Cookies", 179.90, 184.90, 1},
    {229, "Top Whey 3W 900g - Leite", 179.90, 184.90, 1},
    {230, "Top Whey 3W 900g - Chocolate branco com morango", 179.90, 184.90, 1},
    {231, "Top Whey 3W 900g - Chocolate", 179.90, 184.90, 0},
    {232, "Pré-Treino Crack Rumble - Demons Lab (300g) - Pipping Candy", 129.90, 104.90, 3},
    {233, "Pré-Treino Crack Rumble - Demons Lab (300g) - Yellow Madness", 129.90, 104.90, 1},
    {234, "INSANE CLOWN - Demons Lab | Pré-Treino 350g - Blue Vanilla", 129.90, 104.90, 1},
    {235, "INSANE CLOWN - Demons Lab | Pré-Treino 350g - Tutti Frutti", 129.90, 104.90, 0},
    {236, "INSANE CLOWN - Demons Lab | Pré-Treino 350g - Morango com Kiwi", 129.90, 104.90, 0},
    {237, "INSANE CLOWN - Demons Lab | Pré-Treino 350g - Mad Bull", 129.90, 104.90, 1},
    {238, "INSANE CLOWN - Demons Lab | Pré-Treino 350g - Blue Crystal", 129.90, 104.90, 3},
    {239, "INSANE CLOWN - Demons Lab | Pré-Treino 350g - Sour Strips", 129.90, 104.90, 4},
    {240, "INSANE CLOWN - Demons Lab | Pré-Treino 350g - Ponche de frutas", 129.90, 104.90, 0},
    {241, "PRÉ-TREINO CRAZY CLOWN - DEMONS LAB (300g) - Halloween Orange", 129.90, 104.90, 2},
    {242, "PRÉ-TREINO CRAZY CLOWN - DEMONS LAB (300g) - Yellow Blood", 129.90, 104.90, 5},
    {243, "PSYCHO KILLER - Demons Lab | Pré-Treino em Pó 294g - Frutas vermelhas", 129.90, 104.90, 0},
    {244, "PSYCHO KILLER - Demons Lab | Pré-Treino em Pó 294g - Frutas Amarelas", 129.90, 104.90, 0},
    {245, "ÁVORA PW - Darkness | Pré-Treino Líquido 269ml - Maçã Verde", 15.90, 9.90, 0},
    {246, "PANIC PRÉ-TREINO - Adaptogen Science | 355ml - Morango", 15.90, 11.90, 1},
    {247, "V9 PUMP - Shark Pro | Pré-Treino Líquido 269ml - Laranja", 14.90, 9.90, 0},
    {248, "V9 PUMP - Shark Pro | Pré-Treino Líquido 269ml - Cola", 14.90, 9.90, 18},
    {249, "V9 PUMP - Shark Pro | Pré-Treino Líquido 269ml - Limão", 14.90, 9.90, 6},
    {250, "V9 PUMP - Shark Pro | Pré-Treino Líquido 269ml - Energético", 14.90, 9.90, 0},
    {251, "INSANE CLOWN ENERGY - Demons Lab | 269ml - Pink Limonade", 14.90, 9.90, 18},
    {252, "INSANE CLOWN ENERGY - Demons Lab | 269ml - Frutas vermelhas", 14.90, 9.90, 18},
    {253, "Diabo Verde 300g - Morango atômico", 99.90, 79.90, 0},
    {254, "Diabo Verde 300g - Blueberry radioativo", 99.90, 79.90, 1},
    {255, "Diabo Verde 300g - Cherry Lemonade", 99.90, 79.90, 1},
    {256, "Beef Protein 900g - Morango com Maracujá", 189.90, 129.90, 0},
    {257, "Beef Protein 900g - Kiwi com Morango", 189.90, 129.90, 0},
    {258, "Beef Protein 900g - Laranja com Acerola", 189.90, 129.90, 2},
    {259, "Beef Protein 900g - Abacaxi com hortelã", 189.90, 129.90, 2},
    {260, "Beef Protein 900g - Frutas Tropicais", 189.90, 129.90, 0},
    {261, "Beef Protein 900g - Melancia com Limão", 189.90, 129.90, 1},
    {262, "Beef Protein 900g - Frutas Roxas", 189.90, 129.90, 3},
    {263, "100% Whey Dr Peanut 900g - Buenissimo", 189.90, 149.90, 0},
    {264, "100% Whey Dr Peanut 900g - Avelã", 189.90, 149.90, 0},
    {265, "100% Whey Dr Peanut 900g - Bombom italiano", 189.90, 149.90, 1},
    {266, "100% Whey Dr Peanut 900g - Doce de leite", 189.90, 149.90, 0},
    {267, "Mass Monster 3.200 - Chocolate", 149.90, 119.90, 0},
    {268, "Massa Nitro - Morango", 119.90, 84.90, 0},
    {269, "Creamass 3Kg - Chocolate", 119.90, 99.90, 1},
    {270, "Creamass 3Kg - Cookies e Cream", 119.90, 99.90, 0},
    {271, "Creamass 3Kg - Morango", 119.90, 99.90, 0},
    {272, "Creamass 3Kg - Baunilha", 119.90, 99.90, 2},
    {273, "Creatina Black Skull 500g", 109.90, 79.90, 0},
    {274, "Creatina UnderLabz 500g", 109.90, 79.90, 0},
    {275, "Creatina UnderLabz 300g", 79.90, 49.90, 0},
    {276, "Creatina DarkLab 500g", 79.90, 49.90, 0},
    {277, "Creatina Dux 300g", 99.90, 59.90, 30},
    {278, "Creatina Shark Pro", 79.90, 44.90, 1},
    {279, "Creatina Adaptogen", 89.90, 29.90, 37},
    {280, "Creatina Universal 200g", 89.90, 44.90, 4},
    {281, "Creatina Probiotica 300g", 79.90, 49.90, 5},
    {282, "Creatina Harcore 300g", 79.90, 49.90, 12},
    {283, "Creatina Max 100g", 49.90, 33.90, 6},
    {284, "Whey 100% Pure 900g - Cookies e Cream", 149.90, 105.90, 0},
    {285, "Whey 100% Pure 900g - Chocolate", 149.90, 105.90, 0},
    {286, "Whey 100% Pure 900g - Baunilha", 149.90, 105.90, 0},
    {287, "Whey 100% Pure 900g - Gelato di Latte", 149.90, 105.90, 0},
    {288, "Whey 100% Pure 900g - Morango", 149.90, 105.90, 0},
    {289, "Protein Crush 900g - Chocotine", 119.90, 99.90, 1},
    {290, "Protein Crush 900g - Swiss Caramel Macchiato", 119.90, 99.90, 0},
    {291, "Protein Crush 900g - Swiss Chocobear", 119.90, 99.90, 0},
    {292, "Protein Crush 900g - Vitamina de frutas", 119.90, 99.90, 0},
    {293, "Protein Crush 900g - Doce de leite", 119.90, 99.90, 0},
    {294, "Protein Crush 900g - Morango", 119.90, 99.90, 0},
    {295, "Protein Crush 900g - Alpine Milk bear", 119.90, 99.90, 0},
    {296, "La Ganexa 1kg - Leitinho", 79.90, 49.90, 0},
    {297, "La Ganexa 1kg - Cookies", 79.90, 49.90, 0},
    {298, "La Ganexa 1kg - Chocolate Crocante", 79.90, 49.90, 0},
    {299, "La Ganexa 1kg - Leitinho Black", 79.90, 49.90, 0},
    {300, "Dr Peanut 600g - Cookies e Cream", 69.90, 39.90, 21},
    {301, "Dr Peanut 600g - Chocotine", 69.90, 39.90, 7},
    {302, "Dr Peanut 600g - Avelã", 69.90, 39.90, 23},
    {303, "Dr Peanut 600g - Bombom italiano", 69.90, 39.90, 14},
    {304, "Dr Peanut 600g - Buenissimo", 69.90, 39.90, 23},
    {305, "Dr Peanut 600g - Leite em pó", 69.90, 39.90, 22},
    {306, "Dr Peanut 600g - Doce de leite", 69.90, 39.90, 9},
    {307, "Dr Peanut 600g - Banoffee", 69.90, 39.90, 34},
    {308, "Dr Peanut 600g - Beijinho", 69.90, 39.90, 8},
    {309, "Dr Peanut 600g - Pistache", 69.90, 39.90, 2},
    {310, "Dr Peanut 600g - Brownie", 69.90, 39.90, 0},
    {311, "Dr Peanut 600g - Chocolate Branco", 69.90, 39.90, 2},
    {312, "Best Whey 900g - Dadinho", 279.90, 164.90, 0},
    {313, "Best Whey 900g - Toddy", 279.90, 164.90, 0},
    {314, "Best Whey 900g - Milk Shake de Morango", 279.90, 164.90, 5},
    {315, "Tasty ISO 900g - Cookies e Cream", 429.90, 299.90, 0},
    {316, "Tasty ISO 900g - Chocolate Trufado", 429.90, 299.90, 1},
    {317, "Whey Concentrado Dux 900g - Morango", 239.90, 189.90, 0},
    {318, "Whey Concentrado Dux 900g - Butter Cookies", 239.90, 189.90, 0},
    {319, "Whey Concentrado Dux 900g - Baunilha", 239.90, 189.90, 1},
    {320, "Whey Concentrado Dux 900g - Chocolate", 239.90, 189.90, 0},
    {321, "Whey Concentrado Dux 900g - Cookies", 239.90, 189.90, 0},
    {322, "Whey Concentrado Dux 900g - Chocolate Branco", 239.90, 189.90, 0},
    {323, "Whey Concentrado Dux 900g - Pão de Mel", 239.90, 189.90, 1},
    {324, "Warzone 300g - Green Bomb", 105.90, 75.90, 1},
    {325, "Warzone 360g Caffeine Free - Passion ́ Fury", 104.90, 75.90, 1},
    {326, "Boné Crusher 300g - Frutas Amarelas", 84.90, 54.90, 1},
    {327, "Boné Crusher 300g - Frutas vermelhas", 84.90, 54.90, 0},
    {328, "Boné Crusher 300g - Laranja com Pimenta", 84.90, 54.90, 1},
    {329, "N.O Xplosion 240g Caffeine Free - Frutas vermelhas", 119.90, 79.90, 0},
    {330, "Muscle Bonny 300g - Ponche de frutas", 119.90, 83.90, 1},
    {331, "Vasculor 300g - Maçã Verde", 119.90, 84.90, 2},
    {332, "Vasculor 300g - Frutas Amarelas", 119.90, 84.90, 0},
    {333, "Creatina Max 300g", 79.90, 49.90, 38},
    {334, "Creatina Max 500g", 109.90, 74.90, 10},
    {335, "100% Whey Double Tasty - Morango", 149.90, 114.90, 3},
    {336, "100% Whey Double Tasty - Chocolate", 149.90, 114.90, 10},
    {337, "100% Whey Double Tasty - Baunilha", 149.90, 114.90, 4},
    {338, "100% Whey Double Tasty - Cookies", 149.90, 114.90, 0},
    {339, "Fresh Whey - Chocolate com avelã", 279.90, 224.90, 1},
    {340, "Tasty Whey 3W - Limão", 219.90, 214.90, 2},
    {341, "Tasty Whey 3W - Original", 219.90, 214.90, 4},
    {342, "Tasty Whey 3W - Doce de leite", 219.90, 214.90, 0},
    {343, "Tasty Whey 3W - Sorvete de Baunilha", 219.90, 214.90, 2},
    {344, "Tasty Whey 3W - Cookies e Cream", 219.90, 214.90, 3},
    {345, "Tasty Whey 3W - Chocomaltine", 219.90, 214.90, 2},
    {346, "Tasty Whey 3W - Mousse de Maracujá", 219.90, 214.90, 1},
    {347, "Tasty Whey 3W - Creme de banana", 219.90, 214.90, 2},
    {348, "Tasty Whey 3W - Cappuccino", 219.90, 214.90, 2},
    {349, "Tasty Whey 3W - Pistache", 219.90, 214.90, 0},
    {350, "Tasty Whey 3W - Chocolate e Amendoim", 219.90, 214.90, 2},
    {351, "Tasty Whey 3W - Leite condensado", 219.90, 214.90, 1},
    {352, "Tasty Whey 3W - Chiclete", 219.90, 214.90, 0},
    {353, "Tasty Whey 3W - Banoffee", 219.90, 214.90, 6},
    {354, "Tasty Whey 3W - Brigadeiro", 219.90, 214.90, 2},
    {355, "Tasty Whey 3W - Milho Verde", 219.90, 214.90, 0},
    {356, "Tasty Whey 3W - Churros", 219.90, 214.90, 2},
    {357, "Tasty Whey 3W - Chocolate Suíço", 219.90, 214.90, 1},
    {358, "Tasty Whey 3W - Chocotella", 219.90, 214.90, 4},
    {359, "Tasty Whey 3W - Sorvete de coco", 219.90, 214.90, 4},
    {360, "Tasty Whey 3W - Beijinho", 219.90, 214.90, 4},
    {361, "Tasty Whey 3W - Morango", 219.90, 214.90, 4},
    {362, "Dila Pump - Tangerina", 115.90, 75.90, 1},
    {363, "Dila Pump - Kiwi", 115.90, 75.90, 2},
    {364, "Dila Pump - Manga e laranja", 115.90, 75.90, 1},
    {365, "Dila Pump - Limonada", 115.90, 75.90, 2},
    {366, "Panic 300g - Morango", 119.90, 86.90, 0},
    {367, "Panic 300g - Kiwi", 119.90, 86.90, 1},
    {368, "Panic 300g - Limonada", 119.90, 86.90, 1},
    {369, "Panic 300g - Melancia", 119.90, 86.90, 0},
    {370, "Panic 300g - Uva", 119.90, 86.90, 0},
    {371, "Panic 300g - Ponche de frutas", 119.90, 86.90, 1},
    {372, "Panic 300g - Maçã Verde", 119.90, 86.90, 0},
    {373, "Panic 300g - Tangerina", 119.90, 86.90, 3},
    {374, "Panic 300g - Manga e Laranja", 119.90, 86.90, 1},
    {375, "Ávora XT - Neon Berry", 119.90, 84.90, 1},
    {376, "Ávora XT - Orange Storm", 119.90, 84.90, 1},
    {377, "Ávora XT - Bloody Berry", 119.90, 84.90, 0},
    {378, "Ávora PW 300g - Frutas Amarelas", 114.90, 82.90, 2},
    {379, "Ávora PW 300g - Maçã Verde", 114.90, 82.90, 0},
    {380, "Ávora PW 300g - Frutas vermelhas", 114.90, 82.90, 1},
    {381, "C4 Beta Pump Free Cafeína - Laranja", 79.90, 49.90, 3},
    {382, "C4 Beta Pump Free Cafeína - Limão", 79.90, 49.90, 2},
    {383, "C4 Beta Pump Free Cafeína - Melancia", 79.90, 49.90, 3},
    {384, "Horus 300g - Maçã Verde", 114.90, 83.90, 0},
    {385, "Horus 300g - Amora", 114.90, 83.90, 0},
    {386, "Horus 300g - Frutas vermelhas", 114.90, 83.90, 0},
    {387, "Horus 300g - Limão Yuzu", 114.90, 83.90, 1},
    {388, "Horus 300g - Citrus", 114.90, 83.90, 2},
    {389, "Horus 300g - Framboesa 7Belo", 114.90, 83.90, 1},
    {390, "C4 BETA PUMP 225g - Melancia", 79.90, 49.90, 0},
    {391, "C4 BETA PUMP 225g - Maçã Verde", 79.90, 49.90, 1},
    {392, "C4 BETA PUMP 225g - Frutas Amarelas", 79.90, 49.90, 0},
    {393, "C4 BETA PUMP 225g - Frutas Roxas", 79.90, 49.90, 1},
    {394, "C4 BETA PUMP 225g - Limão", 79.90, 49.90, 2},
    {395, "C4 BETA PUMP 225g - Tangerina", 79.90, 49.90, 0}
    };
    // Inicializa o vetor de vendas//
    vector<Venda> vendas; int opcao;
    do{
        cout<<"\n========== SANTORIO SUPLEMENTOS ==========\nProdutos cadastrados: "<<produtos.size()
          <<"\n1 - Listar produtos\n2 - Venda normal (multiplos produtos)\n3 - Venda com desconto (multiplos produtos)\n4 - Repor estoque\n5 - Relatorio de vendas\n6 - Produtos com estoque baixo\n0 - Sair\nEscolha: ";
        if(!(cin>>opcao)){cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');cout<<"Opcao invalida.\n";continue;}
        switch(opcao){
            case 1: listarProdutos(produtos); break;
            case 2: registrarVenda(produtos, vendas, false); break;
            case 3: registrarVenda(produtos, vendas, true); break;
            case 4: reporEstoque(produtos); break;
            case 5: relatorioVendas(vendas); break;
            case 6: estoqueBaixo(produtos); break;
            case 0: cout<<"Sistema encerrado.\n"; break;
            default: cout<<"Opcao invalida.\n";
        }
    }while(opcao!=0);
    return 0;
}