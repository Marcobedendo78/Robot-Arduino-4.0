# Collegamenti elettrici — Robot Arduino 4.0 V2.0

Questa guida accompagna gli schemi grafici presenti in [README.md](../README.md#-schemi-di-collegamento-v20). **Le immagini si riferiscono alla V2.0.** Verificare sempre la serigrafia del proprio PCB.

## Sequenza consigliata per le prove a banco

1. Montare i distanziali, controllare che non vi siano cortocircuiti fra i piani della scheda e verificare la polarità dei connettori di potenza.
2. Prima di collegare i microcontrollori, misurare con multimetro le linee regolate 5 V, 12 V e ogni altra alimentazione prevista.
3. Alimentare i microcontrollori e verificare il corretto avvio del firmware, seriali, I²C e RTC.
4. Verificare i sensori singolarmente tramite i menu test e gli stati seriali.
5. Collegare i driver delle ruote con i motori sospesi, tarare la tensione di alimentazione in base alla versione E192 installata.
6. Verificare frenatura e comando del motore lama **senza disco di taglio**.
7. Solo dopo verifiche indipendenti, testare batteria/BMS e circuito CC/CV di ricarica senza sovraccarichi.
8. Completare prove di sicurezza con arresto hardware, protezioni e controllo del perimetro prima del lavoro all'aperto.

## Schemi originali

- [Driver motori ruote](../Img/Collegamenti_V2_0/01_motori_trazione.webp)
- [Motore lama brushless](../Img/Collegamenti_V2_0/02_motore_lama_brushless.webp)
- [Ricarica batteria LiPo 8S](../Img/Collegamenti_V2_0/03_ricarica_batteria.webp)
- [Sensori del filo perimetrale DX/SX](../Img/Collegamenti_V2_0/04_sensori_filo_perimetrale.webp)
- [Display LCD, pulsanti e alimentazione sensori 5 V](../Img/Collegamenti_V2_0/05_display_pulsanti_5v.webp)

## Avvertenze

Gli schemi provengono dal cablaggio di un prototipo. Le connessioni e i valori riportati sono indicativi della configurazione mostrata: **non sono uno schema di certificazione di prodotto**.

La tensione di alimentazione **non va applicata direttamente ai motori o alla logica senza regolazione e protezioni**. Un convertitore DC/DC non è automaticamente un caricabatterie LiPo idoneo. Usare un sistema di ricarica specifico con controllo CC/CV, BMS 8S compatibile e limitazioni termiche e di corrente appropriate.
