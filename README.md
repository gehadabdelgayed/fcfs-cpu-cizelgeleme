# FCFS CPU Çizelgeleme Simülasyonu

İşletim Sistemleri (UYB207) dersinin final projesi için yaptığım  bir C programı.

Derste gördüğümüz CPU çizelgeleme algoritmalarından FCFS'yi (First Come First Served) seçtim. Bu algoritmada hangi süreç önce gelirse CPU'yu önce o alıyor ve işi bitene kadar bırakmıyor. Bence en anlaşılır algoritma bu olduğu için onunla başladım.

## Program ne yapıyor?

Program çalışınca önce kaç tane süreç olduğunu soruyor. Sonra her süreç için varış zamanını (AT) ve çalışma süresini (BT) istiyor. Süreçler karışık sırayla girilirse önce varış zamanına göre sıralıyor.

Sonra her süreç için şunları hesaplıyor:

- CT: sürecin bittiği zaman
- WT: bekleme süresi (başladığı zaman - geldiği zaman)
- TAT: dönüş süresi (bittiği zaman - geldiği zaman)

En sonda ortalama bekleme süresini ve ortalama dönüş süresini yazıyor, bir de basit bir Gantt şeması çiziyor. Arada CPU boş kalırsa Gantt şemasında BOS yazıyor.

## Nasıl çalıştırılır?

gcc ile derleyip çalıştırmak yeterli:

```
gcc fcfs.c -o fcfs
./fcfs
```

Windows'ta `fcfs.exe` yazarak çalıştırılabilir. Code::Blocks'ta ya da kodu onlinegdb.com'a yapıştırarak da çalıştırılabilir.


