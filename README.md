# PAD Contínuo R36S · PADS 2.5

O PAD sustenta o acompanhamento enquanto você toca outro instrumento. Combine até três timbres, troque a nota e o acorde pelo direcional e ajuste o filtro com o analógico direito. O aplicativo roda no R36S com ArkOS e também tem um simulador para navegador.

**[Baixar PAD Contínuo 2.5 para o R36S](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_5.zip)** · ZIP de 136,1 KiB · ArkOS ARM64

[Todas as versões de 2.0 a 2.5](instalador/README.md) · [Manual 2.5](docs/2.5.md) · [Somas SHA-256](SHA256SUMS)

A versão pública toca com os seis timbres internos e aceita até três WAVs próprios. Os bancos de gravações PADS, Minor e Ennui são opcionais e ficam fora dos ZIPs públicos. Você pode começar a tocar sem baixar nenhum áudio.

## Downloads e manuais

| Versão | Instalador para o R36S | Documentação |
| --- | --- | --- |
| **2.5** | [Baixar ZIP 2.5](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_5.zip) | [Manual](docs/2.5.md) · [Guia ilustrado da edição com WAVs](docs/Guia_Instalacao_PAD_R36S_v2_5.pdf) |
| **2.4** | [Baixar ZIP 2.4](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_4.zip) | [Manual](docs/2.4.md) · [Guia ilustrado da edição com WAVs](docs/Guia_Instalacao_PAD_R36S_v2_4.pdf) |
| **2.3** | [Baixar ZIP 2.3](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_3.zip) | Banco opcional de 12 notas e instruções no ZIP |
| **2.2** | [Baixar ZIP 2.2](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_2.zip) | [Manual e compilação](docs/2.2.md) |
| **2.1** | [Baixar ZIP 2.1](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_1.zip) | Mixer e amostras pessoais |
| **2.0** | [Baixar ZIP 2.0](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2.zip) | Síntese em três camadas |

Para instalar, use um ZIP da tabela. **Code → Download ZIP** baixa o repositório completo. Para experimentar no navegador, acesse o [simulador online 2.5 de acesso restrito](https://padtrio-r36s-lc.leandrocamargoclaro.chatgpt.site) ou baixe o [simulador HTML público 2.2](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/PAD_Continuo_R36S.html).

## Tela Ao vivo da versão 2.5

![PAD 2.5 em Dó com quinta usando Veludo, Cordas e Coral na edição pública](telas/2.5/sintese.png)

*A barra Master indica o volume do PAD. A barra VOL aparece quando o ArkOS permite consultar o volume do sistema. A CPU exibe dois traços enquanto aguarda a leitura.*

| Controle | Ação na tela inicial |
| --- | --- |
| Direita / esquerda | Sobe / desce um semitom por toque. |
| Cima / baixo | Avança / recua entre 18 harmonias, mantendo a nota fundamental. |
| **L1** ou **X** | Alterna maior e menor. Partindo de **Nota**, o primeiro toque seleciona maior. |
| **R1** ou **Y** | Percorre as sétimas conforme o acorde atual. |
| Analógico direito | Direita abre o filtro e esquerda fecha. Cima aumenta a ressonância e baixo diminui. |
| **A** / **B** | **A** toca ou para. **B** abre o Mixer e outro toque abre o editor. |
| **SELECT** / **START** | **SELECT** alterna sustenidos e bemóis. **START** salva o ajuste. Segure os dois juntos para sair. |

**Primeiro teste.** Em uma instalação nova, pressione **A** para ouvir Dó com quinta. Pressione **L1** duas vezes e **R1** uma vez para obter **Cm7**. Dois toques à direita levam a **Dm7**. Pressione **A** para parar.

No Mixer e no editor, **direita aumenta** e **esquerda diminui** o valor selecionado. A regra vale para os volumes, as sete bandas do EQ, o tom, o tempo de transição e a sobreposição. Em **BIB**, direita escolhe o próximo banco e esquerda volta ao anterior.

## Instalação rápida no R36S

1. Desligue o console, faça uma cópia de segurança do cartão e extraia o pacote da 2.5 no computador. Reserve espaço adicional se for importar WAVs. Com um único cartão, use o **TF1-OS**.
2. Copie `PAD Continuo R36S 2.5.sh` e a pasta completa `pad25/` lado a lado em `EASYROMS/ports/`. Se já usa a 2.4, mantenha `pad24/` e [recupere o ajuste de som](docs/2.5.md#migracao) antes de ejetar o cartão.
3. Recoloque o cartão e abra **PORTS → PAD Continuo R36S 2.5**. Configure os 12 comandos e confirme a **direita** na cruz digital. Mova o analógico direito para a direita, solte, aguarde o retorno ao centro e então mova-o para cima e solte.
4. Comece com o volume físico baixo. Pressione **A** e confira se as barras **L** e **R** se movem. Para refazer a calibração, use **Y** em **Tom** para o direcional ou **Y** em **XY** para o analógico.

[Calibração](docs/2.5.md#calibracao) · [Volume, sinal e CPU](docs/2.5.md#indicadores) · [Controles e efeitos](docs/2.5.md#controles) · [Timbres e camadas](docs/2.5.md#bibliotecas) · [Fade](docs/2.5.md#fade) · [Atalhos do simulador](docs/2.5.md#simulador) · [Diagnóstico](docs/2.5.md#diagnostico)

**Validação da 2.5.** A versão do console foi compilada para Linux ARM64. Os testes por software cobriram o mapa dos controles, os dois eixos do analógico, as 18 harmonias, os bancos e o EQ. O simulador foi testado no Chrome. A validação no R36S físico e no Safari continua pendente.
