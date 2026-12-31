# PAD Contínuo R36S · PADS 2.4

O PAD sustenta um som enquanto você toca outro instrumento. Combine até três timbres, mude a tonalidade pelo direcional e regule quanto tempo o som anterior acompanha o próximo. Funciona como aplicativo para R36S com ArkOS e como simulador no navegador.

[Manual da versão 2.4](docs/2.4.md) · [Guia ilustrado de instalação em PDF](docs/Guia_Instalacao_PAD_R36S_v2_4.pdf) · [Simulador 2.4 com acesso restrito](https://padtrio-r36s-lc.leandrocamargoclaro.chatgpt.site)

## Qual versão usar?

| Versão | Disponibilidade |
| --- | --- |
| **2.4 · PADS** | O manual, o PDF e as telas são públicos. O ZIP do console e o HTML offline com as gravações são distribuídos separadamente, em caráter privado. |
| **2.2 · Síntese** | O código e os arquivos para baixar estão neste repositório. [Instalador do R36S 2.2](instalador/PAD_Continuo_R36S_v2_2.zip) · [Simulador HTML 2.2](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/PAD_Continuo_R36S.html) · [Manual e compilação da 2.2](docs/2.2.md) |

A opção **Code → Download ZIP** do GitHub baixa os arquivos do repositório. Para instalar a **2.4** no console, use o pacote `PAD_Continuo_R36S_PADS_v2_4.zip`.

## Novidades da versão 2.4

- **14 timbres PADS** em dois grupos. São 11 gravações em Ré e três em Si menor. O banco Ennui da versão 2.3 continua disponível nas 12 tonalidades.
- **Mistura em três camadas** com escolha de timbre, volume, oitava, filtro e ressonância por voz. Para mudar só uma voz, edite **V1**, **V2** ou **V3**.
- **Transições de nota, acorde e timbre** com tempo total de 0,1 a 10 segundos e sobreposição de 0% a 100%. O gráfico mostra a entrada, a saída e o avanço da troca.
- **Troca de timbre no tom atual** com **Y** na biblioteca do console ou **Manter tom** no simulador.

| BIB · Escolha do timbre | Fade · Tempo e sobreposição |
| --- | --- |
| ![Biblioteca PADS em Ré com 01 Pads selecionado](telas/2.4/biblioteca.png) | ![Curvas de saída e entrada com 4 s de duração e 2 s em comum](telas/2.4/fade.png) |

## Primeiro uso no R36S

1. Desligue o console, faça uma cópia de segurança e extraia o pacote 2.4 no computador. Em um aparelho com um só cartão, use o **TF1-OS**. O TF2-GAME pode ficar vazio.
2. Copie o arquivo `PAD Continuo R36S 2.4.sh` e a pasta completa `pad24/` para **`EASYROMS/ports/`**. Os dois ficam lado a lado. Preserve os jogos e as versões anteriores.
3. Ejete o cartão, recoloque-o e abra **PORTS → PAD Continuo R36S 2.4**. Siga a calibração da tela.
4. Comece com volume baixo. Pressione **A** e solte. As barras **L** e **R** devem se mover. Use **esquerda/direita** para transpor um semitom ou **baixo/cima** para transpor um tom inteiro.
5. Pressione **B** duas vezes e use **L1/R1** até **BIB** ou **Fade**. Em **Fade**, pressione **Y** para experimentar uma transição de 4 segundos com 2 segundos de som conjunto. Volte com **B** e mude a nota.
6. Pressione **A** outra vez para parar. **START** salva o ajuste. Segure **START + SELECT** para sair.

[Instalação e migração da 2.3](docs/2.4.md#instalacao) · [Bibliotecas e camadas](docs/2.4.md#bibliotecas) · [Controles e efeitos](docs/2.4.md#controles) · [Simulador](docs/2.4.md#simulador) · [Diagnóstico](docs/2.4.md#diagnostico)

**Estado dos testes.** A versão 2.4 foi compilada para Linux ARM64. O motor de áudio e os controles foram testados em ambiente de desenvolvimento e o simulador foi verificado no Chrome. A validação no R36S físico e no Safari continua pendente.
