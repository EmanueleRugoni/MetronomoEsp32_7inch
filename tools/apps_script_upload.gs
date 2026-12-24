// ============================================================
//  UPLOAD CLOUD - Web App di Google Apps Script
//  Riceve brani, BPM e playlist dal pannello e li scrive nel foglio "Metronomo - Brani e Playlist".
//
//  Come installarla (una volta sola):
//   1. Apri il foglio > Estensioni > Apps Script, cancella il codice e incolla questo file.
//   2. Distribuisci > Nuova distribuzione > tipo "App web"
//        Esegui come: Me      Chi ha accesso: Chiunque
//   3. Copia l'URL che finisce con /exec e incollalo nella pagina web del pannello
//      (http://metronomo.local > Foglio Google > Indirizzo Apps Script) oppure in secrets.h (SHEET_UPLOAD_URL).
//  Chi conosce l'URL puo' scrivere nel foglio: non condividerlo.
// ============================================================
const SHEET_ID = 'ID_DEL_TUO_FOGLIO';   // metti il tuo ID solo nella copia incollata in Apps Script
const SHEET_GID = 0;   // scheda da riscrivere

function doPost(e) {
  const data = JSON.parse(e.postData.contents);
  const sh = SpreadsheetApp.openById(SHEET_ID).getSheets().filter(s => s.getSheetId() === SHEET_GID)[0];
  const head = [['Playlist', 'Titolo', 'BPM', 'Misura', 'Suddivisione', 'Accenti']];
  const rows = head.concat(data.rows);
  sh.clearContents();
  const rg = sh.getRange(1, 1, rows.length, 6);
  sh.getRange(1, 1, rows.length, 1).setNumberFormat('@');   // testo: "3/4" non diventa una data
  sh.getRange(1, 4, rows.length, 1).setNumberFormat('@');
  sh.getRange(1, 6, rows.length, 1).setNumberFormat('@');   // accenti "2111" restano testo
  rg.setValues(rows);
  return ContentService.createTextOutput(JSON.stringify({ ok: true, rows: data.rows.length }))
    .setMimeType(ContentService.MimeType.JSON);
}
