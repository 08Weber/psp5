# psp5 – egen launcher för PSP med ARK-5

Mörk launcher med en rad spelkort, spelets bild som bakgrund och flikar för spel och appar.
All grafik är egen. Launchern ligger som vanlig app i `ms0:/PSP/GAME/PSP5` och rör aldrig flash0,
så XMB finns alltid kvar (HOME i psp5 = tillbaka till XMB).

## psp5 som ARK:s launcher
psp5 ersätter ARK-5:s egen launcher (arkMenu): filen `ms0:/PSP/SAVEDATA/ARK_01234/VBOOT.PBP` är psp5.
ARK:s "Custom Launcher" i XMB startar då psp5, och med **Inställningar → psp5 → Starta psp5 vid uppstart**
startar PSP:n direkt i psp5 i stället för XMB.

- **Nödutgång:** håll **SELECT** när PSP:n startar – ARK hoppar då över SETTINGS.TXT och du kommer till XMB.
  Håll **START** för att hoppa över alla plugins.
- **Gå till XMB** (Inställningar → Ström och USB) stänger av launcherläget för den sessionen.
- **Tillbaka till arkMenu:** kopiera `ARK_01234/VBOOT_ARKMENU.PBP` till `VBOOT.PBP` (kopia finns även i `backup/`).
- En ARK-uppdatering kan skriva över `VBOOT.PBP` – kopiera då in `dist/PSP/GAME/PSP5/EBOOT.PBP` som `VBOOT.PBP` igen.

## Version 2.2.1

Buggfix efter 2.2.0 (issue #58, och en del av #55).

- **Spel saknades i sin kategori (#58, #47):** en mapp med ett enda spel räknas inte som kategori, men psp5 räknade
  spelen i varje mapp för sig. Låg ett spel ensamt i `ef0:/PSP/GAME/Racing` medan resten låg i `ms0:/PSP/GAME/Racing`
  eller `ISO/Racing` tappade det sin kategori och syntes bara under Alla. Nu räknas mappar med samma namn ihop, i `ISO`
  och `PSP/GAME` på båda lagringarna, oavsett stora och små bokstäver. Test: `sh tools/tests/scan/run.sh`.
- **Startskyddet skickade tyst till XMB (#55):** efter två avbrutna starter gick psp5 som launcher direkt till XMB, även
  när autostarten var av och man själv valde Custom Launcher. Nu gör det så bara när autostarten är på (då behövs det
  för att bryta en startslinga). Är den av blir det en felsäker start. Varför autostarten gav svart skärm på en
  PSP-3000 med ARK 5.3.0 är inte utrett, så #55 är fortfarande öppen.

## Version 2.2.0

Önskemål och buggfix efter 2.1.4 (issues #51, #52, #53). 2.1.5 släpptes aldrig – dess fix finns här.

- **Artister i Musik (#53):** △ växlar låtar → album → artister. En artist visar sina album efter utgivningsår
  (okänt år sist), ett album sina låtar efter spårnummer, som i PowerAmp. Låtlistan sorteras efter albumartist, år,
  album och spår. Albumartist läses ur `TPE2`/`TP2` och M4A:s `aART` (annars artisten), år ur `TYER`/`TDRC`/`TYE`,
  ID3v1 och M4A:s `©day`. Albumartisten håller ihop samlingsskivor ("Various Artists"), och album med samma namn
  hos två artister blir inte längre ett. ○ går tillbaka ett steg: från ett album till albumlistan, från en
  artists albumlista till artistlistan.
- **Spelas nu i helskärm:** START i Musik visar omslaget i 180×180 (`COVER_BIG`, laddas bara när vyn är öppen och
  cachas per storlek) med titel, artist, album, år och förlopp. ✕ pausar låten som spelas, START eller ○ stänger.
  START spelar inte längre den valda låten i listan (det gör ✕).
- **Upprepa:** △ i Spelas nu växlar av → alla (börjar om efter sista låten) → en (låten spelas om när den tar
  slut; ◀ ▶ byter ändå). Sparas som `repeat=` i psp5.cfg och syns som en ikon bredvid blanda.
- **Hörlurskontrollen (PSP-S120/S140):** spela/paus, nästa och föregående låt fungerar överallt i psp5, även med
  släckt skärm (`sceHprmPeekCurrentKey` i `read_pad`). HOLD på kontrollen spärrar knapparna, volymen sköter systemet.
- **Klassisk menylayout:** *Inställningar → Tema → Menylayout → Klassisk (2.0)* ger tillbaka 2.0:s textflikar
  Spel · Appar · Bibliotek · Musik · Media (Sök och Inställningar står kvar som ikoner till höger, L/R går runt
  genom alla sju). Spel och Appar visar alla kort (homebrew under Appar utom i en `g_`-kategori, `s_` lägger allt
  under Appar) och □ → *Flytta till Appar/Spel* flyttar ett kort (`moved.txt`, samma fil som i 2.0). Media har då
  Bilder, Videor och SensMe, och ○ i Musik går tillbaka till fliken man kom från. Bytet gäller direkt, utan omstart;
  `layout=` i psp5.cfg, PS5-layouten är standard. Flikarna krymper (ner till 0,44) för att få plats före sökikonen,
  och på ryska kortas de andra flikarna med "...".
- **SensMe-kanaler (#51):** fjärde kortet i Media. ✕ går till XMB, där kanalerna finns under Musik – psp5 kan inte
  öppna dem direkt.
- **Översatta spel hängde sig på första laddningsskärmen (#52):** psp5 startade `PSP_GAME/SYSDIR/BOOT.BIN` när den
  inte var tom. XMB och ARK:s arkMenu startar alltid `EBOOT.BIN` (eller `EBOOT.OLD` om ISO:n är patchad).
  Fan-översättningar patchar ofta bara `EBOOT.BIN`, så psp5 startade det oöversatta originalet tillsammans med de
  översatta filerna. Nu väljer psp5 startfil på samma sätt som ARK och XMB.
- **Ljusstyrka i Control Center:** en sol med fyra prickar efter skärmbild. ✕ stegar 1 → 2 → 3 → 4 → 1 som
  skärmknappen, och namnet ovanför visar nivån ("Ljusstyrka 3/4"). Nivån ställs in genom `sceImposeSetParam`
  (`PSP_IMPOSE_BACKLIGHT_BRIGHTNESS`), samma väg som XMB och skärmknappen, så nästa tryck på skärmknappen fortsätter
  från rätt nivå. Nekar systemet nivå 4 (den kräver nätadaptern) blir det nivå 1. Utan ARK (PPSSPP) visas
  "Inte tillgängligt". Med tio ikoner är steget 42 px (ikonerna på x = 51 … 429).
- **Större spelstart:** kortet växer tills det täcker hela skärmen (hörnen rätas ut på vägen), står kvar en sekund
  (`LAUNCH_HOLD`) och tonar sedan till svart på 0,35 s (`LAUNCH_FADE`) innan spelet startar, som på PS5. Från
  sökningen är det som förut.
- **Finputs:** jämna avstånd mellan knappar, text och tipsrutor (24 px marginal överallt), upprepa-ikonen och
  play/paus-knappen i förloppsraden står rätt, och noten vid låten som spelas syns även på en markerad rad.
- **Långa översättningar krockar inte längre:** på ryska gick bibliotekets rubrik in i △/□-tipsen, Musiks knapptips
  in i L R-pillret och "Spelas nu" in i upprepa/blanda-ikonerna. Nu krymper texten (och kortas med "…") i stället,
  och Musiks tips släpper ◀ ▶ Spår sist om de ändå inte får plats. I inställningarna tonas raderna under den
  markerade ut innan de når tipspillret (syntes på tyska och ryska, där beskrivningen är fyra–fem rader).
- **Sökningen laddar sina egna ikoner:** träffarna visade bara ikoner som råkade vara laddade från förra fliken –
  appar i den klassiska layouten och spel långt ner i listan fick en tom ruta.

## Version 2.1.4

Buggfix efter 2.1.3 (issue #50).

- **ARK-4 kändes inte igen (#50):** ARK-4 före februari 2026 svarar på `sctrlSEGetVersion` med ett packat värde
  (`major << 24 | minor << 16 | micro << 8 | revision`), som psp5 tog för ARK-5. psp5 skrev då SETTINGS.TXT i
  ARK-5:s format (`cpuclock:333`, `highmem:auto`, `mscache:4k`), som ARK-4 hoppar över – spel startade från psp5
  fick varken överklockning, extra minne eller minneskortscache, och XMB:ns CFW-inställningar visade standardvärden.
  Nu läses huvudversionen ur båda formaten. På ARK-4 läser och skriver `arkcfg.c` inte längre ARK-5-raderna, så
  att filer som en äldre psp5 skrev rensas och psp5 visar det ARK-4 faktiskt använder.

## Version 2.1.3

Buggfixar och önskemål efter 2.1.2 (issues #27, #39, #43, #44).

- **M4A i Musik (#44):** `.m4a` (och `.m4b`) i `MUSIC` listas och spelas. `src/m4a.c` läser MP4-boxarna direkt
  ur filen med sökningar: iTunes-taggarna (`©nam`, `©ART`/`aART`, `©alb`, `trkn`) och omslaget (`covr`) vid
  skanningen, och ljudspårets tabeller (`stsz`, `stco`/`co64`, `stsc`) när låten startar – 4 byte per bildruta.
  `moov` får ligga både före och efter `mdat`. Boxarna läses genom ett 4 KB-fönster per anrop (1–4 läsningar per
  fil vid skanningen i stället för ~50). Under uppspelningen läses 32 KB i förväg (som MP3-bufferten), så att
  ljudet inte hackar när laddartråden läser spelbilder. Utbuffertarna rymmer 2048 prover, ifall avkodaren gör
  HE-AAC:s SBR-del själv. Testet `sh tools/tests/m4a/run.sh` kör `m4a.c` på datorn (med AddressSanitizer) mot
  syntetiska filer från `gen.py`, även avkortade och förstörda. AAC-bildrutorna avkodas en i taget med `sceAudiocodec`
  (`PSP_CODEC_AAC`, ME:s EDRAM). Går första bildrutan inte att avkoda rå provas den med ett ADTS-huvud, och så
  fortsätter låten. HE-AAC spelas som sin AAC-LC-kärna. ALAC och andra kodekar i M4A listas inte – PSP:n kan inte
  avkoda dem.
- **UMD Video (#27):** `ISO/VIDEO/*.iso` (ms0: och ef0:) med `UMD_VIDEO/PLAYLIST.UMD` (eller `UMD_AUDIO`)
  listas i Videor med titel ur skivans PARAM.SFO och ICON0 (`scan_umd_video_isos` i mediatråden). ✕ gör som ARK:s
  `launch_umdvideo_mount` (core/vshctrl/virtual_mp4.c): `sctrlSESetUmdFile`, `sctrlSESetBootConfFileIndex(4)`
  (`MODE_VSHUMD`) och `sctrlSESetDiscType`, sedan `sys_exit_xmb` – launcherläget pausas och XMB startar med ISO:n
  som skiva. En UMD Video-skiva i enheten känns igen av `umd.c` (UMD_VIDEO/PLAYLIST.UMD) och listas också; ✕ går
  till XMB, som spelar skivan. Bara `.iso`, som ARK:s eget stöd i XMB. `find_in_dir` i `iso.c` har nu egen
  sektorbuffert per anrop – mediatråden och huvudtråden kan läsa ISO:er samtidigt.
- **Spelvideor i Videor (#43):** spelens ICON1.PMF listas inte längre i Media → Videor, bara egna filer.
  Förhandsvisningen på korten i Spel finns kvar.
- **Kategorier (#39):** "Alla" i kategoriväljaren räknar alla spel, även de i kategorier (`s_cat_n[t][0]`
  räknade bara spel utan kategori). I en vald kategori visar Spel-raden alla dess spel – gränsen på 8 senast
  spelade gäller bara "Alla". SELECT igen stänger väljaren i stället för att öppna Control Center (HOME gör det).

## Version 2.1.2

Buggfixar efter 2.1.1 (issues #38, #40, #41).

- **Flikbytet hängde (#41):** PSP Go med ARK 5.2.0 frös vid L/R till Media (och Inställningar) direkt efter
  start. Båda läste PICTURE (och VIDEO) på huvudtråden. Nu läser `media_thread` i `ui.c` bilder och videor i
  bakgrunden, efter musikskanningen (en katalogläsning i taget), och `media_poll` byter in listorna i
  huvudtråden. Tills dess visas "Läser in...". Bakgrundsbilderna i inställningarna tar listan från Bilder
  (`ui_pic_count`/`ui_pic_path`) i stället för att läsa PICTURE själva. Listorna läses om efter USB-läget.
- **MP4 i Videor (#38):** `.mp4` i `VIDEO`, `PSP/VIDEO` och `MP_ROOT` listas med sin `.THM`-bild. psp5 kan inte
  spela MP4 (bara PMF via sceMpeg) – ✕ säger att den spelas i XMB → Video. Riktig uppspelning: 2.2.0.
- **Skrivskyddat USB på Linux (#40):** `sceIoSync` på ms0:/ef0: innan USB aktiveras, och ingen skärmbild
  (♪) i USB-läget – en skrivning medan datorn äger minnet kan förstöra FAT, och då monterar Linux det
  skrivskyddat.

## Version 2.1.1

Buggfixar efter 2.1.0 (issues #29–#34, #37).

- **USB-läget (#29):** `sys_usb_start` gör nu exakt som arkMenu i ARK-4 och ARK-5 – ingen
  `scePowerBatteryDisableUsbCharging` (ARK:s laddtimer slår på laddningen igen inom sekunder), ingen
  `usb.prx` och ingen `sceUsbstorBootSetCapacity`. Syns kabeln (0x020) i 5 s utan att datorn ansluter (0x002)
  aktiveras USB om en gång. Varje anrop och varje ändrat `sceUsbGetState()` loggas i minnet och läggs till i
  `<data>/usb.log` först när USB-läget stängs (en skrivning medan datorn har minneskortet kan förstöra FAT).
- **Runtgående navigering (#32):** `step_wrap` i `ui.c` – ett nytt tryck i kanten går runt, en hållen knapp
  stannar. Gäller Spel, biblioteket, musik, bilder, video, sökning och kategorier.
- **△ = Inställningar (#34)** i Spel, Media och biblioteket, som före 2.1.0. Sökningen nås med L/R.
- **Alla spel på Spel-skärmen (#30):** `allgames=1` i psp5.cfg tar bort gränsen på 8 senast spelade.
- **Flytta (#31):** □-menyn i Spel. Egen ordning i `<data>/order.txt`; gäller bland fästa kort, och bland alla
  när `allgames=1`. `start_arrange` ger korten täta platser i den ordning de syns, så inget hoppar.
- **PBOOT.PBP (#37):** finns `PBOOT.PBP` bredvid `EBOOT.PBP` (uppdateringar, TempGBA Single Game) tas titel och
  bilder därifrån, som i XMB (`Entry.art_pboot`, läses i `art_read_part`). Typ och spel-ID kommer från EBOOT.
  En tom `TITLE` behåller mapp-/filnamnet. `Entry` blev större, så listcachen byggs om en gång.

## Version 1.6.0

Önskemål från Reddit. Det som inte alla vill ha är av som standard.

- **Förhandsvisning som i XMB** (`src/preview.c`, Inställningar → psp5 → Spelförhandsvisning, av som standard):
  står man stilla på ett kort i Spel eller Appar i 0,9 s spelas spelets ICON1.PMF i kortet (`sceMpeg`, 8888,
  alfa sätts till fullt) och SND0.AT3 (`sceAtrac`, egen ljudkanal). Styrtråd + en tråd för video och en för ljud;
  musikspelaren går före. Pausas i inställningarna och vid viloläge, stoppas före spelstart. Offset och storlek
  för ICON1/SND0 sparas i `Entry` vid skanningen (PBP-huvudet, ISO:ns `PSP_GAME/`, UMD-skivan).
- **Dubbletter döljs** (`is_dupe` i `ui.c`, `hidedupes=1`): samma spel-ID och titel visas en gång. UMD-skivan räknas inte.
- **DAX** skannas i `ISO/` (libcisoread läser formatet, ARK startar det).
- **Minis:** ikoner smalare än 1,5:1 sträcks inte – de centreras på en suddig, mörkare kopia (`fit_icon`).
  Cachade ikoner tas bort en gång (`cache/icons2`).
- **Batteri:** procent eller tid kvar bredvid batteriet (`battery=1/2`).
- **Egen bakgrundsbild** (`wallpaper=`): en bild ur `PICTURE` (en nivå undermappar) ersätter temats yta när spelet
  saknar egen bild. Beskärs till skärmen och sparas i cachen (`.wal`).
- **Klockan på PSP-1000/ARK-4** efter att batteriet tagits ur: om `sceRtcGetCurrentClockLocalTime` ger fel räknas
  tiden med systemets tidszon och sommartid, i sista hand den råa klockan (`read_clock`).
- **Toppraden** dimmas inte längre i Bibliotek och Musik (hinnan ritas före toppraden).
- `tools/ppsspp-test.ps1` tar `-Exe` och `-Memstick` för en portabel PPSSPP, och CI laddar upp testbygget.

## Version 1.5.4

- **PSP Go: spel startar från internminnet** (#6, #8, #11): startades psp5 från internminnet pekar ARK om `ms0:`
  dit, men bara under psp5:s session. Då skannas `ef0:` direkt, så att spelen startas med Go-lägena. Homebrew på
  `ef0:` startas med 0x152 som i arkMenu (där `redirect_ms0` är på som standard).
- **Launcherläget** slås på igen direkt när inställningarna öppnas (#8), inte först efter första spelstarten.
- **USB-läget** stängs inte direkt längre: knappen som öppnade det ignoreras även när ○ bekräftar, och ett fel
  från `sceUsbActivate` ignoreras som i arkMenu (#10).
- **Snabbare bakgrund:** bilder ritas i remsor om 64 texlar i stället för en stor sprite (#9).
- **Sortering som i XMB** (#7): Inställningar → psp5 → Sortera. Nyaste mappen först, alltså ordningen Homebrew
  Sorter sätter (`sortxmb=1` i `psp5.cfg`).
- **Öppningsljudet** spelas efter att inställningarna lästs in, inte under (#2).
- **Toppraden:** kugghjulet är borta och laddningsblixten är större.

## Version 1.5.3

- **Kategorimappar:** en mapp i `PSP/GAME` utan `EBOOT.PBP` (t.ex. `GAME/PS1/<spel>` eller
  `GAME/Emulators/TempGBA`) genomsöks en nivå ner, som arkMenu gör (`scan_game_dir`, `depth`). Förut syntes
  PS1-spel och appar i sådana mappar inte alls.

## Version 1.5.2

- **Flytta mellan Spel och Appar:** □ på ett kort i Spel eller Appar öppnar en liten alternativmeny (`draw_menu`)
  med kortets namn och *Flytta till Spel/Appar*. ✕ väljer, ○ eller □ stänger, så inget flyttas av misstag. Sparas
  i `<data>/moved.txt`, en rad per kort med `entry_cover_key` (mappnamnet för EBOOT, spel-ID för ISO). UMD-skivan
  har ingen meny. Tipset "□ Alternativ" står svagt bredvid Starta-knappen.
- **Filhanterare** (`src/files.c`, Inställningar → Ström och USB): körs som USB-läget, med resten av psp5 stängt
  (`files_mode` i `main.c`), och spellistan läses om efteråt. ms0: och på PSP Go även ef0: (enhetslista överst),
  aldrig flash0. Mappar först, sorterat på namn; □ markerar, △ (eller ✕ på en fil) öppnar menyn: Klistra in här,
  Kopiera, Flytta, Byt namn, Radera, Ny mapp. Kopiera/flytta/radera körs i en egen tråd (`worker`) med förlopp och
  ○ för att avbryta; en avbruten eller misslyckad kopia städas bort, och ledigt utrymme kontrolleras först
  (`sceIoDevctl` 0x02425818). Flytt på samma enhet är ett `sceIoRename`, annars kopiera + radera. Finns namnet
  redan blir det "namn (2)". Radera frågar alltid, med Avbryt förvalt. Namn skrivs med PSP:ns tangentbord
  (`sceUtilityOsk*`, via `gfx_end_with`). Ledigt utrymme visas med en tunn stapel uppe till höger.

## Version 1.5.1

- **Volymindikator i PS5-stil** (`src/osd.c`): volymknapparna går direkt till systemet, så psp5 läser volymen
  (0–30) och ljud av/på med kärnans `sceImposeGetParam` – ARK hittar funktionen (`sctrlHENFindFunction`, ARK
  översätter NID:en 0x531C9778 för 6.60/6.61, annars prövas 0xDC3BECFF) och kubridges `kuKernelCall` anropar
  den. Ändras värdet glider en stapel in överst i 1,6 s, i alla flikar, inställningarna och USB-läget. Utan ARK
  (PPSSPP) visas inget.
- **Spola i musiken** (`seek_to` i `src/music.c`): kort tryck på ← / → byter låt när knappen släpps, håll i
  0,35 s för att spola (8, sedan 20 och 45 sekunder per sekund). Avkodaren startas om vid rätt byte i filen:
  Xing-tabellen för VBR, annars proportionellt, och sedan första giltiga bildrutan (samma version, lager och
  frekvens som låtens första, och en giltig bildruta direkt efter). De första 8 bildrutorna efter ett hopp får
  misslyckas utan att låten byts: PSP:ns avkodare svarar `MP3_END` (0x80671402) i stället för ett fel på en
  bildruta som saknar data från bildrutorna före (bitreservoaren). Spolningen stannar en sekund före slutet.
- **Omslag i musiken** (`art_load_cover`, `music_cover_data`): ur ID3-taggens APIC/PIC (helst framsidan, v2.2–2.4
  med unsynchronisation), annars `cover.jpg`, `folder.jpg`, `front.jpg`, `album.jpg`, `cover.png` eller
  `folder.png` i albummappen. JPEG avkodas med libjpeg-turbo (skalas ner redan i avkodaren), PNG med libpng.
  64×64 med rundade hörn, sparas i `cache/` per album och laddas i laddartråden. `loader_stop` körs nu före
  `music_term`, eftersom laddaren läser musiklistan.
- **Laddningsanimation:** medan batteriet laddas sveper fyllningen från nivån upp till fullt, med en blixt bredvid.
- Testskript `tools/tests/media.txt` och nya testkommandon: `hold KNAPP:N`, `volume N`, `charging 0/1`, `battery N`.

## Version 1.5.0

- **Teman** (`src/theme.c`, ny flik *Tema* i inställningarna): PS5 (som förut), PS5:s konsolskal (Midnight
  Black, Cosmic Red, Nova Pink, Starlight Blue, Galactic Purple, Deep Earth-serien Volcanic Red/Cobalt Blue/
  Sterling Silver och Chroma Indigo/Teal/Pearl) och PS1–PS4 som PS5:s inställning *Utseende*: PS1 grå med
  handkontrollens symboler, PS2 mörk med blå torn och klot, PS3 med XMB-vågen och PS4 blå med vågor och
  partiklar. Allt ritas i kod. Markerat tema förhandsvisas i inställningarna, ✕ väljer det. Temat färgar
  bakgrunden (när spelet saknar bild), inställningarna, USB-läget, laddningsskärmen, platshållarkorten,
  reglagen, musikens förlopp och laddningsprickarna. *Spelens bilder i bakgrunden* kan stängas av – då syns
  temat alltid och inga bakgrundsbilder laddas. Sparas i `psp5.cfg` (`theme=`, `themeart=`).
- **Snabbare ritning:** inställningarna bröt om kategoribeskrivningen (många `text_width`) för varje rad i varje
  bildruta – nu bara när texten byts. Flikarnas och knapptipsens bredd mäts bara om när något ändras.
  `gfx.c` binder inte om samma textur (och tömmer inte texturcachen) för varje form i rad. Ytan under
  spelets bild ritas inte när bilden täcker hela skärmen. Ikonens medelfärg räknas direkt ur texturen
  i stället för på en kopia (46 KB mindre att kopiera per ikon).
- **Rättat:** en bakgrundsbild som laddades klart precis när markeringen flyttade kastades och laddades sedan
  aldrig igen om man gick tillbaka till spelet (`s_bg_last` i `src/loader.c`). En trasig katalogpost i en ISO
  (för kort post eller för långt namn) kunde läsas utanför sektorbufferten (`src/iso.c`).
- Testskript `tools/tests/theme.txt`; `settings.txt` och `lang.txt` har ett steg till för den nya fliken.

## Version 1.4.0

- **PSP Go** – samma EBOOT på alla modeller: `sys_set_root` (`src/system.c`) väljer `g_root` efter argv[0].
  Startas psp5 från `ef0:` (PSP Go:s internminne) ligger psp5:s filer (`ef0:/PSP5`), standardmappen för ARK och
  `SEPLUGINS` där, och tipstexterna visar `ef0:/`. Spel (`ISO`, `PSP/GAME`) och musik (`MUSIC`) söks alltid både
  på `ms0:` och `ef0:`, som arkMenu – så även ett Memory Stick Micro i en PSP Go. Spel på `ef0:` startas med ARK:s
  apityper för internminnet (0x125/0x126 ISO och PSN, 0x155 PS1; homebrew som vanligt 0x141), och uppdateringar
  (`PBOOT.PBP`) söks på båda. Ingen UMD-tråd på PSP Go (modell 4). Tidigare letade psp5 bara på `ms0:`, så
  spel i `ef0:/PSP/GAME` och musik i `ef0:/MUSIC` syntes inte på PSP Go.
  Release-zipparna `psp5-v1.4.0-PSPGo-ARK5.zip` och `-PSPGo-ARK4.zip` har samma EBOOT som ARK5/ARK4-zipparna,
  bara med en READ ME för PSP Go (`tools/make_release.py`).
- **Inställningar på PSP Go** (`src/settings.c`, modell 4): *Stäng av Pausa spel* (`disablepause`) och
  *Behåll det pausade spelet* (`hibblock`) visas, *Stäng av UMD-enheten* döljs – som i arkMenu.
- **Bygge i GitHub Actions** (`.github/workflows/build.yml`): båda versionerna och alla fyra zipparna.

## Version 1.3.3

- **Startskydd mot semi-brick** (`src/main.c`): `ms0:/PSP5/starting` skapas först av allt vid start och innehåller
  antalet starter i rad som inte blev klara. Filen tas bort när menyn har gått i 5 s och musiklistan är inläst,
  eller när ett spel startas eller något väljs i inställningarna.
  - 1 misslyckad start: **felsäker start** – ingen startskärm, ingen musik, ingen UMD-tråd, `ms0:/PSP5/cache` töms
    och en toast visas.
  - 2 i rad som ARK:s launcher: psp5 går direkt till XMB (`sys_exit_xmb`, launcherläget pausas) och skriver 1 i
    filen, så att nästa start som launcher blir felsäker i stället för XMB igen.
  - Pausat launcherläge slås på igen först när en start har blivit klar (`sys_resume_launcher`), inte direkt i `sys_init`.
- **Viloläge utan grafik:** när PSP:n somnar ritas två svarta bildrutor, sedan väntar psp5 med `sceKernelDelayThread`
  i stället för att rita hela tiden medan PSP:n somnar och vaknar. Ingen startskärm efter viloläge i felsäkert läge.
- `sctrlArkSetConfig` anropas bara med en konfiguration som gick att läsa (`IS_ARK_CONFIG`).
- HOME-menyn i spel: psp5 finns inte i minnet då (LoadExec startar om systemet) och startar spel med exakt samma
  anrop som arkMenu. Hjälptext om plugins och ARK:s kombination L + R + START + ↓ i INSTALL.md.

## Version 1.3.2

- **Ingen meny innan startskärmen efter viloläge:** "vaknat klart" (`PSP_POWER_CB_RESUME_COMPLETE`) kommer ungefär
  en sekund efter att skärmen tänts, och fram till dess syntes menyn. Nu ritas skärmen svart redan när PSP:n
  somnar (`PSP_POWER_CB_SUSPENDING`) och hålls svart tills den har vaknat klart, sedan startskärmen
  (`sleep_and_wake` i `src/main.c`, högst 4 s vaken utan signal). Musiken pausas när PSP:n somnar.
  Testskript: `tools/tests/resume.txt` (`sleep 1`, `resume 1`).

## Version 1.3.1

- **Ingen startskärm efter ett spel:** som ARK:s launcher startas psp5 om när ett spel avslutas. Före spelstart
  skapas `ms0:/PSP5/ingame`; finns filen när psp5 startar tas den bort och startskärmen hoppas över.
  Som vanlig app skapas filen inte (då går systemet till XMB efter spelet).
- **Startskärm efter viloläge:** en strömcallback (`scePowerRegisterCallback`, `PSP_POWER_CB_RESUME_COMPLETE`)
  visar startskärmen igen när PSP:n väcks med sidoknappen. Startljudet räknas fram på nytt i ljudtråden
  (`sound_prepare_boot`), musik pausas under tiden och korten glider in igen (`ui_replay_intro`).
  Testskript: `tools/tests/resume.txt` (`resume 1` låtsas att PSP:n vaknade).
- **UMD-skivan först under Spel** (`src/umd.c`): en tråd tittar efter skivan som arkMenu gör (sceUmdCheckMedium,
  sceUmdActivate, vänta på PSP_UMD_READY) och läser `disc0:/PSP_GAME/PARAM.SFO`. Skivan läggs in först i listan
  när den sätts i och tas bort när den tas ut, och markeringen ligger kvar på samma spel. Den sparas aldrig i listcachen.
  Start: apitype 0x120 med `disc0:/PSP_GAME/SYSDIR/EBOOT.BIN`, eller 0x160 med `ms0:/PSP/GAME/<DISC_ID>/PBOOT.PBP`
  om en uppdatering finns. I testbygget fungerar `ms0:/PSP5/fakeumd/` som skiva (testskript `tools/tests/umd.txt`).

## Version 1.3

- **ARK-4 och ARK-5, PSP-1000/2000/3000:** två byggen – `tools/build.sh` (ARK-5, länkar ArkCtrl) och
  `tools/build.sh ark4` (ARK-4, `-DPSP5_ARK4`, utan ArkCtrl → `dist-ark4/`). Båda känner av ARK-versionen
  (`sctrlSEGetVersion()`: 4/5) och modellen (`kuKernelGetModel()`: 0 = PSP-1000) vid start. På ARK-4 läses
  ARK-konfigurationen via en egen SystemCtrlForUser-import (`src/ark4stub.S`) och SETTINGS.TXT skrivs i
  ARK-4:s format (overclock/defaultclock/powersave, highmem/mscache på/av). PSP-1000 döljer extra minne och
  USB-laddning.
- **"ARK not found"-felet:** `sctrlHENGetVersion()` ger bara mellanversionen (0 på ARK 5.0.x) – nu används
  huvudversionen.
- **Musik:** fliken Musik spelar MP3 från `ms0:/MUSIC` (sceMp3, egen tråd, `src/music.c`), som XMB:s spelare.
- **Startskärm som PS5:** grå logga på svart → hälsovarning med mörkblå bokeh → gyllene damm → ljuskägla.
- Heapen lämnar 7 MB fritt (ARK:s RECOVERY.PRX behöver 4 MB).

## Startskärm och bibliotek (1.2.0)

- **Startskärm:** ljuspartiklar virvlar in mot mitten, möts i en blixt och lämnar psp5-loggan kvar medan ett
  eget ackord spelas. Allt ritas och räknas fram i `src/boot.c` / `src/sound.c`. Valfri knapp hoppar över;
  stängs av under Inställningar → psp5 → Startanimation (`bootanim=0` i `ms0:/PSP5/psp5.cfg`).
- **Bibliotek:** tredje fliken (L/R). Alla spel och appar i ett rutnät med 5 kolumner, ↑↓←→ flyttar,
  □ växlar sortering (namn / senast tillagda).

## Språk
Alla texter finns i `src/lang.c` (engelska, svenska, tyska, franska, spanska, italienska, nederländska,
portugisiska, ryska, japanska). Språket följer PSP:ns systemspråk; svenska väljs manuellt under
Inställningar → psp5 → Språk (sparas i `ms0:/PSP5/psp5.cfg`).

## Ljud
Egna gränssnittsljud (`src/sound.c`) räknas fram vid start – inga ljudfiler och inga ljud från någon konsol.
Tick vid bläddring, swish vid flikbyte, toner för välj/tillbaka och ett ackord när ett spel startar.
Av/på under Inställningar → psp5 → Systemljud (sparas i `ms0:/PSP5/psp5.cfg`). WAV-förhandslyssning i `docs/sounds/`.

## Inställningar (△)
Ser ut som PS5:s inställningar och läser/skriver samma filer som arkMenu:
- **psp5:** autoboot, systemljud, startanimation, språk, sortering av Spel och Appar (namn / som i XMB –
  följer t.ex. Homebrew Sorter), dölj dubbletter, batteri (ikon / procent / tid kvar), spelförhandsvisning,
  rensa bildcache, version
- **Tema:** spelens bilder i bakgrunden, egen bakgrundsbild ur `PICTURE`, PS5-färgerna och PS1–PS4
- **Prestanda:** CPU i spel / XMB, extra minne, minneskortscache, ISO-cache
- **System:** USB-laddning, WPA2, logotyper, dölj bilder/MAC/DLC, lampor, UMD, analogspak, regioner m.m.
- **Plugins:** slå av/på rader i `ARK_01234/PLUGINS.TXT` och `SEPLUGINS/PLUGINS.TXT`
- **Ström och USB:** USB-läge, XMB, viloläge, starta om, stäng av, återställningsmeny

CFW-inställningarna (`SETTINGS.TXT`) skrivs i exakt samma format som arkMenu och gäller efter omstart.
Okända rader och kommentarer behålls.

## Installera på PSP:n
1. Koppla in PSP:n med USB.
2. Kopiera `dist/PSP` till minneskortets rot (så att filen hamnar i `PSP/GAME/PSP5/EBOOT.PBP`).
3. Som ARK-launcher: kopiera samma fil till `PSP/SAVEDATA/ARK_01234/VBOOT.PBP` (spara arkMenu som `VBOOT_ARKMENU.PBP` först).
4. (Valfritt) Förbered omslag: `py tools\covers.py E:\` (E: = PSP:n).
5. Starta "psp5" från XMB → Spel → Memory Stick, eller via ARK:s Custom Launcher.

## Kontroller
| Knapp | Funktion |
|---|---|
| ← → / spaken | bläddra (håll för att gå snabbare) |
| L / R | byt flik (Spel / Appar) |
| ✕ eller START (○ med japansk knappinställning) | starta |
| △ | inställningar |
| SELECT | kategorier (mappar i ISO och PSP/GAME) |
| HOME | Control Center: viloläge, USB, filer, inställningar, XMB, starta om, stäng av |

## Vad som visas
- `ms0:/ISO` (+ en nivå undermappar): `.iso`, `.cso`, `.zso` – fliken **Spel**
- `ms0:/PSP/GAME/*/EBOOT.PBP`: PSN- och PS1-spel under **Spel**, övrigt under **Appar**
- UMD-skivan i enheten: först under **Spel** och i **Bibliotek**

Spel startas med samma systemctrl-anrop som ARK-5:s arkMenu (`src/launch.c`), inklusive
installerade uppdateringar (`PBOOT.PBP`), patchade ISO:er (`EBOOT.OLD`) och okrypterad `BOOT.BIN`.
Före start frigörs allt: laddartråd, texturer, typsnitt, GU och spellistan.

## Bilder och cache
Kort- och bakgrundsbilder letas i den här ordningen:
1. `ms0:/PSP5/covers/<nyckel>.ico|.bg` – från `tools/covers.py` (nyckel = DISC_ID för ISO och UMD, mappnamn för EBOOT)
2. `ms0:/PSP5/cache/` – skapas av launchern själv första gången ett spel visas
3. ICON0/PIC1 inuti spelet

Bara korten nära markeringen laddas (i en bakgrundstråd), och bakgrunden laddas först när
markeringen stått still en kort stund. Spellistan cachas i `ms0:/PSP5/cache/list.bin`, så oförändrade
filer läses inte om. Ta bort `ms0:/PSP5/cache` (eller Inställningar → Rensa bildcache) om något ser fel ut – den byggs upp igen.

### Egna omslag
Lägg bilder i `tools/covers-src/` (eller ange `--src`), namngivna efter spel-ID eller titel:
`ULUS10041.jpg` eller `Mitt Spel.png` → kortbild, `ULUS10041_bg.jpg` → bakgrund.
Bilderna beskärs automatiskt. Flaggor: `--force` (skriv om alla), `--clean` (ta bort omslag
för spel som inte finns kvar), `--dry-run`.

## Bygga (Windows + WSL1)
Verktygskedjan (pspdev + psp-cfw-sdk) ligger i WSL1-distron `pspdev` (`C:\WSL\pspdev`).
WSL1 används med flit – WSL2 slår på hypervisorn, som krockar med VMware.

```
wsl -d pspdev --exec bash /mnt/c/path/to/psp5/tools/build.sh
powershell -ExecutionPolicy Bypass -File tools\run-ppsspp.ps1      # testa i PPSSPP
```

| Skript | Gör |
|---|---|
| `tools/setup-wsl.sh` | installerar pspdev + paket i WSL (körs som root) |
| `tools/build.sh` | bygger till `dist/PSP/GAME/PSP5/EBOOT.PBP` |
| `tools/make_icon.py` | ritar psp5:s egen ICON0/PIC1 till `res/` |
| `tools/make_testdata.py` | påhittade testspel (iso/cso/zso/EBOOT) i `testdata/` |
| `tools/run-ppsspp.ps1` | kopierar till PPSSPP:s minneskort och startar |
| `tools/ppsspp-capture.ps1` | skickar tangenter till PPSSPP och tar skärmdump |
| `tools/covers.py` | förbereder omslag på minneskortet |
| `tools/build.sh test` | testbygge med skriptat testläge (`src/testrun.c`) till `dist-test/` |
| `tools/ppsspp-test.ps1` | kör ett testskript (`tools/tests/*.txt`) i PPSSPP och sparar skärmdumpar – utan tangenttryck |

PPSSPP saknar ARK:s systemctrl, så där visas "ARK hittades inte" när man trycker ✕.
Själva spelstarten måste provas på PSP:n.

## Källkod
| Fil | Innehåll |
|---|---|
| `src/main.c` | start, huvudloop, frigöring före spelstart |
| `src/ui.c` | layout, animationer, flikar |
| `src/gfx.c` | liten GU-renderare + intraFont-text |
| `src/loader.c` | bakgrundstråd som laddar bilder |
| `src/art.c`, `src/image.c` | omslag/cache, PNG, skalning, oskärpa, NTX-format |
| `src/scan.c`, `src/iso.c`, `src/sfo.c` | skanning, ISO/CSO/ZSO, PARAM.SFO |
| `src/launch.c` | start via ARK-5 systemctrl |
| `src/settings.c` | inställningsskärmen |
| `src/arkcfg.c`, `src/plugins.c` | ARK:s SETTINGS.TXT och PLUGINS.TXT |
| `src/system.c` | USB, ström, XMB, återställningsmeny |
