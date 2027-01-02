# PAD Contínuo R36S · PADS 2.6

**[Abrir simulador on-line 2.6](https://pad-r36s-simulador.leandrocamargoclaro.chatgpt.site)** · Safari e Chrome · Sem instalação

No MacBook, abra o link acima com o volume baixo e clique em **Tocar pad**. Quando aparecer **AO VIVO**, use ← e → para mudar de nota e ↑ e ↓ para trocar de acorde. Clique em **Parar pad** para encerrar.

[Controles do simulador](docs/2.6.md#simulador) · [Baixar simulador para uso offline (ZIP)](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/simulador/PAD_Continuo_R36S_2_6_offline.zip)

Combine três timbres e sustente um acorde enquanto toca outro instrumento. A versão 2.6 traz **reverb e eco independentes em V1, V2 e V3**, um único indicador de volume Master e a carga da bateria ao lado da CPU.

**[Baixar o instalador 2.6 para o R36S](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_6.zip)** · 147,5 KiB · ArkOS ARM64

[Manual ilustrado 2.6](docs/2.6.md) · [Atualizar da 2.5](docs/2.6.md#migracao) · [Todos os instaladores](instalador/README.md) · [SHA-256](SHA256SUMS)

A edição pública inclui seis timbres de síntese. O console aceita até três WAVs próprios e bancos opcionais. Os pacotes públicos e o simulador do repositório funcionam sem gravações externas.

## Como ajustar os efeitos de uma pista

1. Na tela **Ao vivo**, pressione **B** duas vezes. Use **L1/R1** para escolher **V1**, **V2** ou **V3**.
2. Pressione **X** para ir à coluna **Efeitos da camada**. Escolha **Reverb**, **Cauda**, **Eco**, **Tempo** ou **Retorno** com cima e baixo. Direita aumenta e esquerda diminui.
3. Para ouvir a pista sozinha, volte com **B**, entre no Mixer com **B** e pressione **Y** na pista. **START** salva o conjunto das três pistas, sem o solo.

| Ao vivo | Editor da pista V2 |
| --- | --- |
| ![Master, CPU e carga na tela inicial](telas/2.6/inicio.png) | ![Eco da pista Cordas com intervalo de 350 ms](telas/2.6/pistas.png) |

*Imagens geradas pelo programa. CPU e bateria usam valores de teste.*

**Atalho no Mixer.** Pressione **B** uma vez, selecione a pista com cima e baixo e use **L1/R1** até Reverb ou Eco. Os mesmos valores aparecem no editor. Na página **FX**, deixe Reverb geral e Shimmer em 0% para comparar apenas os efeitos individuais.

## Downloads e manuais

| Versão | Instalador para o R36S | Documentação |
| --- | --- | --- |
| **2.6** | [Baixar ZIP 2.6](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_6.zip) | [Manual](docs/2.6.md) · [Guia em PDF](docs/Guia_Instalacao_PAD_R36S_v2_6.pdf) · [Efeitos por pista](docs/2.6.md#efeitos) · [Abrir simulador](https://pad-r36s-simulador.leandrocamargoclaro.chatgpt.site) |
| **2.5** | [Baixar ZIP 2.5](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_5.zip) | [Manual](docs/2.5.md) · [Guia ilustrado da edição com WAVs](docs/Guia_Instalacao_PAD_R36S_v2_5.pdf) |
| **2.4** | [Baixar ZIP 2.4](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_4.zip) | [Manual](docs/2.4.md) · [Guia ilustrado da edição com WAVs](docs/Guia_Instalacao_PAD_R36S_v2_4.pdf) |
| **2.3** | [Baixar ZIP 2.3](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_3.zip) | Banco opcional de 12 notas e instruções no ZIP |
| **2.2** | [Baixar ZIP 2.2](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_2.zip) | [Manual e compilação](docs/2.2.md) |
| **2.1** | [Baixar ZIP 2.1](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_1.zip) | Mixer e amostras pessoais |
| **2.0** | [Baixar ZIP 2.0](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2.zip) | Síntese em três camadas |

Para instalar no console, use o ZIP da versão escolhida na tabela. O botão **Code → Download ZIP** baixa todo o repositório.

## Controles ao vivo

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

1. Desligue o aparelho, faça uma cópia de segurança do cartão e extraia o [ZIP 2.6](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2_6.zip). Para um único cartão, use **TF1-OS**.
2. Copie `PAD Continuo R36S 2.6.sh` e `pad26/` lado a lado em `EASYROMS/ports/`. Quem usa a 2.5 pode copiar o ajuste salvo e os WAVs seguindo a [migração](docs/2.6.md#migracao). Mantenha a versão anterior até conferir o som.
3. Ejete o cartão, recoloque-o no R36S e abra **PORTS → PAD Continuo R36S 2.6**. Faça a [calibração](docs/2.6.md#calibracao). Comece com volume baixo e pressione **A**.
4. Observe **Master**, **CPU** e **BAT**. A bateria mostra `--%` quando não há leitura disponível. Os medidores L/R mostram o sinal de saída.

[Indicação de bateria](docs/2.6.md#indicadores) · [Controles](docs/2.6.md#controles) · [Bibliotecas](docs/2.6.md#bibliotecas) · [Fade](docs/2.6.md#fade) · [Guia do simulador](docs/2.6.md#simulador) · [Diagnóstico](docs/2.6.md#diagnostico) · [Compilação e testes](docs/2.6.md#desenvolvimento)

**Validação.** Testes de áudio e controles em software, execução ARM64 com QEMU e interface web em Chromium e WebKit. A leitura da bateria foi testada com dados simulados. Ainda falta conferir o R36S físico e o Safari em um aparelho Apple.
