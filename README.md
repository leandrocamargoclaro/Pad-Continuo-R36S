# PAD Contínuo R36S · PADS 2.5

O PAD sustenta o acompanhamento enquanto você toca outro instrumento. Combine até três timbres, troque a nota e o acorde pelo direcional e ajuste o filtro com o analógico direito. O aplicativo roda no R36S com ArkOS e também tem um simulador para navegador.

[Manual da versão 2.5](docs/2.5.md) · [Guia ilustrado em PDF](docs/Guia_Instalacao_PAD_R36S_v2_5.pdf) · [Simulador online 2.5 · acesso restrito](https://padtrio-r36s-lc.leandrocamargoclaro.chatgpt.site)

## Qual arquivo usar?

| Versão | Onde encontrar |
| --- | --- |
| **2.5 · PADS** | O manual, as telas e o guia de instalação são públicos. O pacote do console `PAD_Continuo_R36S_PADS_v2_5.zip` e o HTML offline com as gravações têm distribuição privada. |
| **2.4 · PADS** | [Manual da versão anterior](docs/2.4.md) · [Guia de instalação 2.4](docs/Guia_Instalacao_PAD_R36S_v2_4.pdf) |
| **2.2 · Síntese** | [Instalador público do R36S](instalador/PAD_Continuo_R36S_v2_2.zip) · [Simulador HTML público](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/PAD_Continuo_R36S.html) · [Código e compilação](docs/2.2.md) |

**Code → Download ZIP** baixa o conteúdo público deste repositório. Para instalar a 2.5 com os 26 áudios, use o pacote privado indicado acima.

## O que mudou na tela Ao vivo

![PAD 2.5 tocando Ré com o volume do sistema, o Master, a CPU e os medidores de sinal esquerdo e direito](telas/2.5/inicio.png)

*Os valores de VOL e CPU na imagem são ilustrativos. O console mostra o Master do PAD em azul e, quando o ArkOS permite a leitura, o volume do aparelho em verde.*

| Controle | Ação na tela inicial |
| --- | --- |
| Direita / esquerda | Sobe / desce um semitom por toque. |
| Cima / baixo | Avança / recua entre 18 harmonias, mantendo a nota fundamental. |
| **L1** ou **X** | Alterna maior e menor. Partindo de **Nota**, o primeiro toque seleciona maior. |
| **R1** ou **Y** | Percorre as sétimas conforme o acorde atual. |
| Analógico direito | Direita abre o filtro e esquerda fecha. Cima aumenta a ressonância e baixo diminui. |
| **A** / **B** | **A** toca ou para. **B** abre o Mixer e outro toque abre o editor. |
| **SELECT** / **START** | **SELECT** alterna sustenidos e bemóis. **START** salva o ajuste. Segure os dois juntos para sair. |

**Experimente em Ré.** Com **01 Pads** em **D** e harmonia **Nota**, pressione **L1** duas vezes e **R1** uma vez. A tela deve indicar **Dm7**. Pressione direita para subir um semitom e esquerda para voltar a **Dm7**.

No Mixer e no editor, **direita aumenta** e **esquerda diminui** o valor selecionado. A regra vale para os volumes, as sete bandas do EQ, o tom, o tempo de transição e a sobreposição. Em **BIB**, direita escolhe o próximo banco e esquerda volta ao anterior.

## Instalação rápida no R36S

1. Desligue o console, faça uma cópia de segurança do cartão e extraia o pacote da 2.5 no computador. Reserve 200 MB livres. Com um único cartão, use o **TF1-OS**.
2. Copie `PAD Continuo R36S 2.5.sh` e a pasta completa `pad25/` lado a lado em `EASYROMS/ports/`. Se já usa a 2.4, mantenha `pad24/` e [recupere o ajuste de som](docs/2.5.md#migracao) antes de ejetar o cartão.
3. Recoloque o cartão e abra **PORTS → PAD Continuo R36S 2.5**. Configure os 12 comandos e confirme a **direita** na cruz digital. Mova o analógico direito para a direita, solte, aguarde o retorno ao centro e então mova-o para cima e solte.
4. Comece com o volume físico baixo. Pressione **A** e confira se as barras **L** e **R** se movem. Para refazer a calibração, use **Y** em **Tom** para o direcional ou **Y** em **XY** para o analógico.

[Calibração](docs/2.5.md#calibracao) · [Volume, sinal e CPU](docs/2.5.md#indicadores) · [Controles e efeitos](docs/2.5.md#controles) · [Timbres e camadas](docs/2.5.md#bibliotecas) · [Fade](docs/2.5.md#fade) · [Atalhos do simulador](docs/2.5.md#simulador) · [Diagnóstico](docs/2.5.md#diagnostico)

**Validação da 2.5.** A versão do console foi compilada para Linux ARM64. Os testes por software cobriram o mapa dos controles, os dois eixos do analógico, as 18 harmonias, os bancos e o EQ. O simulador foi testado no Chrome. A validação no R36S físico e no Safari continua pendente.
