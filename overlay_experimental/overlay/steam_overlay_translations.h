#ifndef _STEAM_OVERLAY_TRANSLATIONS_H
#define _STEAM_OVERLAY_TRANSLATIONS_H

#include <string>


// Column indices match valid_languages[] in steam_overlay.cpp.
// Column 31 is Malay; columns 0..30 keep their original order.
// 31 - Malay
const int TRANSLATION_NUMBER_OF_LANGUAGES = 32;
const int TRANSLATION_BUFFER_SIZE = 256;

// Returns the localized string, falling back to English when the entry is empty
// or the language index is invalid.  New/missing translations may be left empty
// instead of duplicating the English text.
inline const char *translation_get(
    const char table[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE],
    int language)
{
    if (language < 0 || language >= TRANSLATION_NUMBER_OF_LANGUAGES) {
        language = 0;
    }
    const char *text = table[language];
    if (!text || !text[0]) {
        return table[0];
    }
    return text;
}

// Combines a translated label with an ImGui hidden ID suffix, e.g. "##button".
inline std::string translation_label(const char *text, const char *id)
{
    return std::string(text) + id;
}

// C:\Program Files (x86)\Steam\tenfoot\resource\localization\tenfoot_*.txt
// Friends_Indicator_Chat
const char translationChat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Chat",

	// 1 - Arabic
  u8"الدردشة",

	// 2 - Bulgarian
  u8"Чат",

	// 3 - Simplified Chinese
  u8"聊天",

	// 4 - Traditional Chinese
  u8"聊天",

	// 5 - Czech
  u8"Chat",

	// 6 - Danish
  u8"Chat",

	// 7 - Dutch
  u8"Chat",

	// 8 - Finnish
  u8"Chat",

	// 9 - French
  u8"Chat",

	// 10 - German
  u8"Chat",

	// 11 - Greek
  u8"Συνομιλία",

	// 12 - Hungarian
  u8"Csevegés",

	// 13 - Italian
  u8"Chat",

	// 14 - Japanese
  u8"チャット",

	// 15 - Korean
  u8"채팅",

	// 16 - Norwegian
  u8"Chat",

	// 17 - Polish
  u8"Czat",

	// 18 - Portuguese
  u8"Chat",

	// 19 - Brazilian Portuguese
  u8"Chat",

	// 20 - Romanian
  u8"Chat",

	// 21 - Russian
  u8"Чат",

	// 22 - Spanish
  u8"Chat",

	// 23 - Latin American
  u8"Chat",

	// 24 - Swedish
  u8"Chatt",

	// 25 - Thai
  u8"แชท",

	// 26 - Turkish
  u8"Sohbet",

	// 27 - Ukrainian
  u8"Чат",

	// 28 - Vietnamese
  u8"Trò chuyện",

	// 29 - Croatian
  u8"Chat",
  
  // 30 - Indonesian
  u8"Obrolan",


	// 31 - Malay
  u8"Sembang",
};

const char translationCopyId[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Copy ID",

	// 1 - Arabic
  u8"نسخ المعرف",

	// 2 - Bulgarian
  u8"Копиране на ID",

	// 3 - Simplified Chinese
  u8"复制 ID",

	// 4 - Traditional Chinese
  u8"複製 ID",

	// 5 - Czech
  u8"Kopírovat ID",

	// 6 - Danish
  u8"Kopiér ID",

	// 7 - Dutch
  u8"ID kopiëren",

	// 8 - Finnish
  u8"Kopioi ID",

	// 9 - French
  u8"Copier l'ID",

	// 10 - German
  u8"ID kopieren",

	// 11 - Greek
  u8"Αντιγραφή ID",

	// 12 - Hungarian
  u8"ID másolása",

	// 13 - Italian
  u8"Copia ID",

	// 14 - Japanese
  u8"IDをコピー",

	// 15 - Korean
  u8"ID 복사",

	// 16 - Norwegian
  u8"Kopier ID",

	// 17 - Polish
  u8"Kopiuj ID",

	// 18 - Portuguese
  u8"Copiar ID",

	// 19 - Brazilian Portuguese
  u8"Copiar ID",

	// 20 - Romanian
  u8"Copiază ID",

	// 21 - Russian
  u8"Копировать SteamID",

	// 22 - Spanish
  u8"Copiar ID",

	// 23 - Latin American
  u8"Copiar ID",

	// 24 - Swedish
  u8"Kopiera ID",

	// 25 - Thai
  u8"คัดลอก ID",

	// 26 - Turkish
  u8"ID'yi Kopyala",

	// 27 - Ukrainian
  u8"Копіювати ID",

	// 28 - Vietnamese
  u8"Sao chép ID",

	// 29 - Croatian
  u8"Kopiraj ID",
  
  // 30 - Indonesian
  u8"Salin ID",
  

	// 31 - Malay
  u8"Salin ID",
};

const char translationTestAchievement[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Test achievement",

	// 1 - Arabic
  u8"اختبار الإنجاز",

	// 2 - Bulgarian
  u8"Тестване на постижение",

	// 3 - Simplified Chinese
  u8"测试成就",

	// 4 - Traditional Chinese
  u8"測試成就",

	// 5 - Czech
  u8"Otestovat úspěch",

	// 6 - Danish
  u8"Test præstation",

	// 7 - Dutch
  u8"Prestatie testen",

	// 8 - Finnish
  u8"Testaa saavutus",

	// 9 - French
  u8"Tester le succès",

	// 10 - German
  u8"Erfolg testen",

	// 11 - Greek
  u8"Δοκιμή επιτεύγματος",

	// 12 - Hungarian
  u8"Teljesítmény tesztelése",

	// 13 - Italian
  u8"Testa obiettivo",

	// 14 - Japanese
  u8"実績をテスト",

	// 15 - Korean
  u8"업적 테스트",

	// 16 - Norwegian
  u8"Test prestasjon",

	// 17 - Polish
  u8"Testuj osiągnięcie",

	// 18 - Portuguese
  u8"Testar conquista",

	// 19 - Brazilian Portuguese
  u8"Testar conquista",

	// 20 - Romanian
  u8"Testează realizarea",

	// 21 - Russian
  u8"Тестовое достижение",

	// 22 - Spanish
  u8"Probar logro",

	// 23 - Latin American
  u8"Probar logro",

	// 24 - Swedish
  u8"Testa prestation",

	// 25 - Thai
  u8"ทดสอบความสำเร็จ",

	// 26 - Turkish
  u8"Test Başarımı",

	// 27 - Ukrainian
  u8"Перевірити досягнення",

	// 28 - Vietnamese
  u8"Kiểm tra thành tựu",

	// 29 - Croatian
  u8"Testiraj postignuće",
  
  // 30 - Indonesian
  u8"Uji pencapaian",
  

	// 31 - Malay
  u8"Uji pencapaian",
};

// C:\Program Files (x86)\Steam\tenfoot\resource\localization\tenfoot_*.txt
// Friends_ProfileDetails_Action_InviteToGame
const char translationInvite[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Invite to Game",

	// 1 - Arabic
  u8"دعوة إلى اللعبة",

	// 2 - Bulgarian
  u8"Покана в игра",

	// 3 - Simplified Chinese
  u8"邀请加入游戏",

	// 4 - Traditional Chinese
  u8"邀請至遊戲",

	// 5 - Czech
  u8"Pozvat do hry",

	// 6 - Danish
  u8"Inviter til spil",

	// 7 - Dutch
  u8"Uitnodigen voor spel",

	// 8 - Finnish
  u8"Kutsu peliin",

	// 9 - French
  u8"Inviter à jouer",

	// 10 - German
  u8"Zum Spiel einladen",

	// 11 - Greek
  u8"Πρόσκληση σε παιχνίδι",

	// 12 - Hungarian
  u8"Meghívás játékba",

	// 13 - Italian
  u8"Invita al gioco",

	// 14 - Japanese
  u8"ゲームに招待",

	// 15 - Korean
  u8"게임에 초대",

	// 16 - Norwegian
  u8"Inviter til spill",

	// 17 - Polish
  u8"Zaproś do gry",

	// 18 - Portuguese
  u8"Convidar para o jogo",

	// 19 - Brazilian Portuguese
  u8"Convidar para o jogo",

	// 20 - Romanian
  u8"Invită în joc",

	// 21 - Russian
  u8"Пригласить в игру",

	// 22 - Spanish
  u8"Invitar al juego",

	// 23 - Latin American
  u8"Invitar al juego",

	// 24 - Swedish
  u8"Bjud in till spel",

	// 25 - Thai
  u8"เชิญเข้าร่วมเกม",

	// 26 - Turkish
  u8"Oyuna Davet Et",

	// 27 - Ukrainian
  u8"Запросити до гри",

	// 28 - Vietnamese
  u8"Mời vào trò chơi",

	// 29 - Croatian
  u8"Pozovi u igru",
  
  // 30 - Indonesian
  u8"Undang ke game",
  

	// 31 - Malay
  u8"Jemput ke Permainan",
};

const char translationInviteAll[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Invite all",

	// 1 - Arabic
  u8"دعوة الجميع",

	// 2 - Bulgarian
  u8"Покани всички",

	// 3 - Simplified Chinese
  u8"邀请全部",

	// 4 - Traditional Chinese
  u8"邀請全部",

	// 5 - Czech
  u8"Pozvat všechny",

	// 6 - Danish
  u8"Inviter alle",

	// 7 - Dutch
  u8"Iedereen uitnodigen",

	// 8 - Finnish
  u8"Kutsu kaikki",

	// 9 - French
  u8"Inviter tout le monde",

	// 10 - German
  u8"Alle einladen",

	// 11 - Greek
  u8"Πρόσκληση όλων",

	// 12 - Hungarian
  u8"Összes meghívása",

	// 13 - Italian
  u8"Invita tutti",

	// 14 - Japanese
  u8"全員を招待",

	// 15 - Korean
  u8"모두 초대",

	// 16 - Norwegian
  u8"Inviter alle",

	// 17 - Polish
  u8"Zaproś wszystkich",

	// 18 - Portuguese
  u8"Convidar todos",

	// 19 - Brazilian Portuguese
  u8"Convidar todos",

	// 20 - Romanian
  u8"Invită pe toți",

	// 21 - Russian
  u8"Пригласить всех",

	// 22 - Spanish
  u8"Invitar a todos",

	// 23 - Latin American
  u8"Invitar a todos",

	// 24 - Swedish
  u8"Bjud in alla",

	// 25 - Thai
  u8"เชิญทั้งหมด",

	// 26 - Turkish
  u8"Herkesi davet et",

	// 27 - Ukrainian
  u8"Запросити всіх",

	// 28 - Vietnamese
  u8"Mời tất cả",

	// 29 - Croatian
  u8"Pozovi sve",
  
  // 30 - Indonesian
  u8"Undang semua",
  

	// 31 - Malay
  u8"Jemput semua",
};

// C:\Program Files (x86)\Steam\tenfoot\resource\localization\tenfoot_*.txt
// friends_chat_accept_game_invite
const char translationJoin[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Join Lobby",

	// 1 - Arabic
  u8"الانضمام إلى اللوبي",

	// 2 - Bulgarian
  u8"Присъединяване към лобито",

	// 3 - Simplified Chinese
  u8"接受游戏邀请",

	// 4 - Traditional Chinese
  u8"接受遊戲邀請",

	// 5 - Czech
  u8"Připojit se do lobby",

	// 6 - Danish
  u8"Deltag i lobby",

	// 7 - Dutch
  u8"Deelnemen aan lobby",

	// 8 - Finnish
  u8"Liity lobbiin",

	// 9 - French
  u8"Accepter l'invitation au jeu",

	// 10 - German
  u8"Lobby beitreten",

	// 11 - Greek
  u8"Συμμετοχή στο lobby",

	// 12 - Hungarian
  u8"Csatlakozás a lobbyhoz",

	// 13 - Italian
  u8"Unisciti alla lobby",

	// 14 - Japanese
  u8"ロビーに参加",

	// 15 - Korean
  u8"로비 참가",

	// 16 - Norwegian
  u8"Bli med i lobby",

	// 17 - Polish
  u8"Dołącz do lobby",

	// 18 - Portuguese
  u8"Entrar no lobby",

	// 19 - Brazilian Portuguese
  u8"Entrar no lobby",

	// 20 - Romanian
  u8"Intră în lobby",

	// 21 - Russian
  u8"Принять приглашение в игру",

	// 22 - Spanish
  u8"Unirse a la sala",

	// 23 - Latin American
  u8"Unirse a la sala",

	// 24 - Swedish
  u8"Gå med i lobby",

	// 25 - Thai
  u8"เข้าร่วมล็อบบี้",

	// 26 - Turkish
  u8"Oyun Davetini Kabul Et",

	// 27 - Ukrainian
  u8"Приєднатися до лобі",

	// 28 - Vietnamese
  u8"Tham gia sảnh",

	// 29 - Croatian
  u8"Pridruži se lobiju"
  
  // 30 - Indonesian
  u8"Gabung ke lobi",
  

	// 31 - Malay
  u8"Sertai Lobi",
};

// C:\Program Files (x86)\Steam\tenfoot\resource\localization\tenfoot_*.txt
// friends_chat_game_invite_details
const char translationInvitedYouToJoinTheGame[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"%s has invited you to play %llu",

	// 1 - Arabic
  u8"%s دعاك للعب %llu",

	// 2 - Bulgarian
  u8"%s ви покани да играете %llu",

	// 3 - Simplified Chinese
  u8"%s 已邀请您玩 %llu",

	// 4 - Traditional Chinese
  u8"%s 邀請您一同遊玩 %llu",

	// 5 - Czech
  u8"%s tě pozval ke hře %llu",

	// 6 - Danish
  u8"%s har inviteret dig til at spille %llu",

	// 7 - Dutch
  u8"%s heeft je uitgenodigd om %llu te spelen",

	// 8 - Finnish
  u8"%s kutsui sinut pelaamaan peliä %llu",

	// 9 - French
  u8"%s vous a invité à jouer à %llu",

	// 10 - German
  u8"%s hat dich eingeladen, %llu zu spielen",

	// 11 - Greek
  u8"Ο χρήστης %s σας προσκάλεσε να παίξετε %llu",

	// 12 - Hungarian
  u8"%s meghívott, hogy játssz ezzel: %llu",

	// 13 - Italian
  u8"%s ti ha invitato a giocare a %llu",

	// 14 - Japanese
  u8"%sが%lluをプレイするよう招待しました",

	// 15 - Korean
  u8"%s님이 %llu 플레이에 초대했습니다",

	// 16 - Norwegian
  u8"%s inviterte deg til å spille %llu",

	// 17 - Polish
  u8"%s zaprosił cię do gry %llu",

	// 18 - Portuguese
  u8"%s convidou você para jogar %llu",

	// 19 - Brazilian Portuguese
  u8"%s convidou você para jogar %llu",

	// 20 - Romanian
  u8"%s te-a invitat să joci %llu",

	// 21 - Russian
  u8"%s приглашает вас в %llu",

	// 22 - Spanish
  u8"%s te ha invitado a jugar %llu",

	// 23 - Latin American
  u8"%s te ha invitado a jugar %llu",

	// 24 - Swedish
  u8"%s har bjudit in dig till att spela %llu",

	// 25 - Thai
  u8"%s เชิญคุณให้เล่น %llu",

	// 26 - Turkish
  u8"%s sizi %llu oynamaya davet etti",

	// 27 - Ukrainian
  u8"%s запрошує вас пограти в %llu",

	// 28 - Vietnamese
  u8"%s đã mời bạn chơi %llu",

	// 29 - Croatian
  u8"%s te pozvao da igraš %llu"
  
  // 30 - Indonesian
  u8"%s mengundang Anda bermain %llu",
  

	// 31 - Malay
  u8"%s telah menjemput anda untuk bermain %llu",
};

// C:\Program Files (x86)\Steam\tenfoot\resource\localization\tenfoot_*.txt
// Broadcast_Notification_Accept_Request
const char translationAccept[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Accept",

	// 1 - Arabic
  u8"قبول",

	// 2 - Bulgarian
  u8"Приемане",

	// 3 - Simplified Chinese
  u8"接受",

	// 4 - Traditional Chinese
  u8"接受",

	// 5 - Czech
  u8"Přijmout",

	// 6 - Danish
  u8"Accepter",

	// 7 - Dutch
  u8"Accepteren",

	// 8 - Finnish
  u8"Hyväksy",

	// 9 - French
  u8"Accepter",

	// 10 - German
  u8"Annehmen",

	// 11 - Greek
  u8"Αποδοχή",

	// 12 - Hungarian
  u8"Elfogad",

	// 13 - Italian
  u8"Accetta",

	// 14 - Japanese
  u8"承諾",

	// 15 - Korean
  u8"수락",

	// 16 - Norwegian
  u8"Godta",

	// 17 - Polish
  u8"Akceptuj",

	// 18 - Portuguese
  u8"Aceitar",

	// 19 - Brazilian Portuguese
  u8"Aceitar",

	// 20 - Romanian
  u8"Acceptă",

	// 21 - Russian
  u8"Принять",

	// 22 - Spanish
  u8"Aceptar",

	// 23 - Latin American
  u8"Aceptar",

	// 24 - Swedish
  u8"Acceptera",

	// 25 - Thai
  u8"ยอมรับ",

	// 26 - Turkish
  u8"Kabul et",

	// 27 - Ukrainian
  u8"Прийняти",

	// 28 - Vietnamese
  u8"Chấp nhận",

	// 29 - Croatian
  u8"Prihvati"
  
  // 30 - Indonesian
  u8"Terima",
  

	// 31 - Malay
  u8"Terima",
};

// C:\Program Files (x86)\Steam\tenfoot\resource\localization\tenfoot_*.txt
// Broadcast_Notification_Ignore_Request
const char translationRefuse[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Ignore",

	// 1 - Arabic
  u8"تجاهل",

	// 2 - Bulgarian
  u8"Игнориране",

	// 3 - Simplified Chinese
  u8"忽略",

	// 4 - Traditional Chinese
  u8"忽略",

	// 5 - Czech
  u8"Ignorovat",

	// 6 - Danish
  u8"Ignorer",

	// 7 - Dutch
  u8"Negeren",

	// 8 - Finnish
  u8"Ohita",

	// 9 - French
  u8"Ignorer",

	// 10 - German
  u8"Ignorieren",

	// 11 - Greek
  u8"Αγνόηση",

	// 12 - Hungarian
  u8"Figyelmen kívül hagy",

	// 13 - Italian
  u8"Ignora",

	// 14 - Japanese
  u8"無視",

	// 15 - Korean
  u8"무시",

	// 16 - Norwegian
  u8"Ignorer",

	// 17 - Polish
  u8"Ignoruj",

	// 18 - Portuguese
  u8"Ignorar",

	// 19 - Brazilian Portuguese
  u8"Ignorar",

	// 20 - Romanian
  u8"Ignoră",

	// 21 - Russian
  u8"Отклонить",

	// 22 - Spanish
  u8"Ignorar",

	// 23 - Latin American
  u8"Ignorar",

	// 24 - Swedish
  u8"Ignorera",

	// 25 - Thai
  u8"ไม่สนใจ",

	// 26 - Turkish
  u8"Yok say",

	// 27 - Ukrainian
  u8"Ігнорувати",

	// 28 - Vietnamese
  u8"Bỏ qua",

	// 29 - Croatian
  u8"Ignoriraj"
  
  // 30 - Indonesian
  u8"Abaikan",
  

	// 31 - Malay
  u8"Abaikan",
};

// C:\Program Files (x86)\Steam\tenfoot\resource\localization\tenfoot_*.txt
// Friends_ProfileDetails_Action_SendMessage
const char translationSend[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Send Message",

	// 1 - Arabic
  u8"إرسال رسالة",

	// 2 - Bulgarian
  u8"Изпращане на съобщение",

	// 3 - Simplified Chinese
  u8"发送消息",

	// 4 - Traditional Chinese
  u8"傳送訊息",

	// 5 - Czech
  u8"Odeslat zprávu",

	// 6 - Danish
  u8"Send besked",

	// 7 - Dutch
  u8"Bericht sturen",

	// 8 - Finnish
  u8"Lähetä viesti",

	// 9 - French
  u8"Envoyer un message",

	// 10 - German
  u8"Nachricht senden",

	// 11 - Greek
  u8"Αποστολή μηνύματος",

	// 12 - Hungarian
  u8"Üzenet küldése",

	// 13 - Italian
  u8"Invia messaggio",

	// 14 - Japanese
  u8"メッセージを送信",

	// 15 - Korean
  u8"메시지 보내기",

	// 16 - Norwegian
  u8"Send melding",

	// 17 - Polish
  u8"Wyślij wiadomość",

	// 18 - Portuguese
  u8"Enviar mensagem",

	// 19 - Brazilian Portuguese
  u8"Enviar mensagem",

	// 20 - Romanian
  u8"Trimite mesaj",

	// 21 - Russian
  u8"Отправить сообщение",

	// 22 - Spanish
  u8"Enviar mensaje",

	// 23 - Latin American
  u8"Enviar mensaje",

	// 24 - Swedish
  u8"Skicka meddelande",

	// 25 - Thai
  u8"ส่งข้อความ",

	// 26 - Turkish
  u8"İleti Gönder",

	// 27 - Ukrainian
  u8"Надіслати повідомлення",

	// 28 - Vietnamese
  u8"Gửi tin nhắn",

	// 29 - Croatian
  u8"Pošalji poruku",
  
  // 30 - Indonesian
  u8"Kirim pesan",
  

	// 31 - Malay
  u8"Hantar Mesej",
};

const char translationUserPlaying[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Username: %s (%llu) playing %u",

	// 1 - Arabic
  u8"المستخدم: %s (%llu) يلعب %u",

	// 2 - Bulgarian
  u8"Потребител: %s (%llu) играе %u",

	// 3 - Simplified Chinese
  u8"用户名：%s (%llu) 正在玩 %u",

	// 4 - Traditional Chinese
  u8"使用者名稱：%s (%llu) 正在玩 %u",

	// 5 - Czech
  u8"Uživatelské jméno: %s (%llu) hraje %u",

	// 6 - Danish
  u8"Brugernavn: %s (%llu) spiller %u",

	// 7 - Dutch
  u8"Gebruikersnaam: %s (%llu) speelt %u",

	// 8 - Finnish
  u8"Käyttäjänimi: %s (%llu) pelaa %u",

	// 9 - French
  u8"Nom d'utilisateur : %s (%llu) joue à %u",

	// 10 - German
  u8"Benutzername: %s (%llu) spielt %u",

	// 11 - Greek
  u8"Χρήστης: %s (%llu) παίζει %u",

	// 12 - Hungarian
  u8"Felhasználónév: %s (%llu) játszik: %u",

	// 13 - Italian
  u8"Nome utente: %s (%llu) sta giocando a %u",

	// 14 - Japanese
  u8"ユーザー名: %s (%llu) が %u をプレイ中",

	// 15 - Korean
  u8"사용자 이름: %s (%llu)님이 %u 플레이 중",

	// 16 - Norwegian
  u8"Brukernavn: %s (%llu) spiller %u",

	// 17 - Polish
  u8"Nazwa użytkownika: %s (%llu) gra w %u",

	// 18 - Portuguese
  u8"Utilizador: %s (%llu) jogando %u",

	// 19 - Brazilian Portuguese
  u8"Usuário: %s (%llu) jogando %u",

	// 20 - Romanian
  u8"Nume utilizator: %s (%llu) joacă %u",

	// 21 - Russian
  u8"Имя пользователя: %s (%llu) играет в %u",

	// 22 - Spanish
  u8"Usuario: %s (%llu) jugando %u",

	// 23 - Latin American
  u8"Usuario: %s (%llu) jugando %u",

	// 24 - Swedish
  u8"Användarnamn: %s (%llu) spelar %u",

	// 25 - Thai
  u8"ชื่อผู้ใช้: %s (%llu) กำลังเล่น %u",

	// 26 - Turkish
  u8"Kullanıcı Adı: %s (%llu) %u oynuyor ",

	// 27 - Ukrainian
  u8"Користувач: %s (%llu) грає в %u",

	// 28 - Vietnamese
  u8"Tên người dùng: %s (%llu) đang chơi %u",

	// 29 - Croatian
  u8"Korisničko ime: %s (%llu) igra %u",
  
  // 30 - Indonesian
  u8"Nama pengguna: %s (%llu) bermain %u",
  

	// 31 - Malay
  u8"Nama pengguna: %s (%llu) sedang bermain %u",
};

const char translationTotalTime[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"%uh %um",

	// 1 - Arabic
  u8"%uس %uد",

	// 2 - Bulgarian
  u8"%uч %uм",

	// 3 - Simplified Chinese
  u8"%uh %um",

	// 4 - Traditional Chinese
  u8"%uh %um",

	// 5 - Czech
  u8"%uh %um",

	// 6 - Danish
  u8"%ut %um",

	// 7 - Dutch
  u8"%uu %um",

	// 8 - Finnish
  u8"%ut %um",

	// 9 - French
  u8"%uh %um",

	// 10 - German
  u8"%uh %um",

	// 11 - Greek
  u8"%uω %uλ",

	// 12 - Hungarian
  u8"%uó %up",

	// 13 - Italian
  u8"%uh %um",

	// 14 - Japanese
  u8"%u時間 %u分",

	// 15 - Korean
  u8"%u시간 %u분",

	// 16 - Norwegian
  u8"%ut %um",

	// 17 - Polish
  u8"%ug %um",

	// 18 - Portuguese
  u8"%uh %um",

	// 19 - Brazilian Portuguese
  u8"%uh %um",

	// 20 - Romanian
  u8"%uo %um",

	// 21 - Russian
  u8"%uh %um",

	// 22 - Spanish
  u8"%uh %um",

	// 23 - Latin American
  u8"%uh %um",

	// 24 - Swedish
  u8"%ut %um",

	// 25 - Thai
  u8"%u ชม. %u นาที",

	// 26 - Turkish
  u8"%us %ud",

	// 27 - Ukrainian
  u8"%uг %uхв",

	// 28 - Vietnamese
  u8"%ugiờ %uphút",

	// 29 - Croatian
  u8"%uh %um",
  
  // 30 - Indonesian
  u8"%u jam %u mnt",
  

	// 31 - Malay
  u8"%uj %um",
};

const char translationTotalTimeText[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Total: %s  Session: %s",

	// 1 - Arabic
  u8"الإجمالي: %s  الجلسة: %s",

	// 2 - Bulgarian
  u8"Общо: %s  Сесия: %s",

	// 3 - Simplified Chinese
  u8"合计: %s  会话: %s",

	// 4 - Traditional Chinese
  u8"總遊戲時數： %s  此遊戲階段： %s",

	// 5 - Czech
  u8"Celkem: %s  Relace: %s",

	// 6 - Danish
  u8"I alt: %s  Session: %s",

	// 7 - Dutch
  u8"Totaal: %s  Sessie: %s",

	// 8 - Finnish
  u8"Yhteensä: %s  Istunto: %s",

	// 9 - French
  u8"Total : %s  Session : %s",

	// 10 - German
  u8"Gesamt: %s  Sitzung: %s",

	// 11 - Greek
  u8"Σύνολο: %s  Συνεδρία: %s",

	// 12 - Hungarian
  u8"Összesen: %s  Munkamenet: %s",

	// 13 - Italian
  u8"Totale: %s  Sessione: %s",

	// 14 - Japanese
  u8"合計: %s  セッション: %s",

	// 15 - Korean
  u8"전체: %s  세션: %s",

	// 16 - Norwegian
  u8"Totalt: %s  Økt: %s",

	// 17 - Polish
  u8"Łącznie: %s  Sesja: %s",

	// 18 - Portuguese
  u8"Total: %s  Sessão: %s",

	// 19 - Brazilian Portuguese
  u8"Total: %s  Sessão: %s",

	// 20 - Romanian
  u8"Total: %s  Sesiune: %s",

	// 21 - Russian
  u8"Всего: %s  Сессия: %s",

	// 22 - Spanish
  u8"Total: %s  Sesión: %s",

	// 23 - Latin American
  u8"Total: %s  Sesión: %s",

	// 24 - Swedish
  u8"Totalt: %s  Session: %s",

	// 25 - Thai
  u8"รวม: %s  เซสชัน: %s",

	// 26 - Turkish
  u8"Toplam: %s  Oturum: %s",

	// 27 - Ukrainian
  u8"Загалом: %s  Сеанс: %s",

	// 28 - Vietnamese
  u8"Tổng: %s  Phiên: %s",

	// 29 - Croatian
  u8"Ukupno: %s  Sesija: %s",
  
  // 30 - Indonesian
  u8"Total: %s  Sesi: %s",
  

	// 31 - Malay
  u8"Jumlah: %s  Sesi: %s",
};

const char translationRenderer[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Renderer: %s",

	// 1 - Arabic
  u8"Renderer: %s",

	// 2 - Bulgarian
  u8"Renderer: %s",

	// 3 - Simplified Chinese
  u8"渲染器：%s",

	// 4 - Traditional Chinese
  u8"渲染器：%s",

	// 5 - Czech
  u8"Renderer: %s",

	// 6 - Danish
  u8"Renderer: %s",

	// 7 - Dutch
  u8"Renderer: %s",

	// 8 - Finnish
  u8"Renderer: %s",

	// 9 - French
  u8"Moteur de rendu : %s",

	// 10 - German
  u8"Renderer: %s",

	// 11 - Greek
  u8"Renderer: %s",

	// 12 - Hungarian
  u8"Renderer: %s",

	// 13 - Italian
  u8"Renderer: %s",

	// 14 - Japanese
  u8"Renderer: %s",

	// 15 - Korean
  u8"Renderer: %s",

	// 16 - Norwegian
  u8"Renderer: %s",

	// 17 - Polish
  u8"Renderer: %s",

	// 18 - Portuguese
  u8"Renderizador: %s",

	// 19 - Brazilian Portuguese
  u8"Renderizador: %s",

	// 20 - Romanian
  u8"Renderer: %s",

	// 21 - Russian
  u8"Рендер: %s",

	// 22 - Spanish
  u8"Renderizador: %s",

	// 23 - Latin American
  u8"Renderizador: %s",

	// 24 - Swedish
  u8"Renderer: %s",

	// 25 - Thai
  u8"Renderer: %s",

	// 26 - Turkish
  u8"Görüntüleyici: %s",

	// 27 - Ukrainian
  u8"Renderer: %s",

	// 28 - Vietnamese
  u8"Renderer: %s",

	// 29 - Croatian
  u8"Renderer: %s",
  
  // 30 - Indonesian
  u8"Renderer: %s",
  

	// 31 - Malay
  u8"Pemapar: %s",
};

const char translationToggleUserInfo[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Toggle User Info",

	// 1 - Arabic
  u8"تبديل معلومات المستخدم",

	// 2 - Bulgarian
  u8"Превключване на потребителската информация",

	// 3 - Simplified Chinese
  u8"显示/隐藏用户信息",

	// 4 - Traditional Chinese
  u8"顯示/隱藏使用者資訊",

	// 5 - Czech
  u8"Přepnout info o uživateli",

	// 6 - Danish
  u8"Skift brugerinfo",

	// 7 - Dutch
  u8"Gebruikersinfo wisselen",

	// 8 - Finnish
  u8"Vaihda käyttäjätiedot",

	// 9 - French
  u8"Afficher/masquer les infos utilisateur",

	// 10 - German
  u8"Benutzerinfo umschalten",

	// 11 - Greek
  u8"Εναλλαγή πληροφοριών χρήστη",

	// 12 - Hungarian
  u8"Felhasználói infó váltása",

	// 13 - Italian
  u8"Attiva/disattiva info utente",

	// 14 - Japanese
  u8"ユーザー情報を切り替え",

	// 15 - Korean
  u8"사용자 정보 전환",

	// 16 - Norwegian
  u8"Veksle brukerinformasjon",

	// 17 - Polish
  u8"Przełącz informacje o użytkowniku",

	// 18 - Portuguese
  u8"Alternar informações do utilizador",

	// 19 - Brazilian Portuguese
  u8"Alternar informações do usuário",

	// 20 - Romanian
  u8"Comută info utilizator",

	// 21 - Russian
  u8"Показать/скрыть информацию о пользователе",

	// 22 - Spanish
  u8"Alternar información de usuario",

	// 23 - Latin American
  u8"Alternar información de usuario",

	// 24 - Swedish
  u8"Växla användarinformation",

	// 25 - Thai
  u8"สลับข้อมูลผู้ใช้",

	// 26 - Turkish
  u8"Kullanıcı Bilgilerini Aç/Kapat",

	// 27 - Ukrainian
  u8"Перемкнути інформацію про користувача",

	// 28 - Vietnamese
  u8"Chuyển thông tin người dùng",

	// 29 - Croatian
  u8"Prebaci informacije o korisniku",
  
  // 30 - Indonesian
  u8"Alihkan info pengguna",
  

	// 31 - Malay
  u8"Tukar Maklumat Pengguna",
};

const char translationShowAchievements[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Show Achievements",

	// 1 - Arabic
  u8"عرض الإنجازات",

	// 2 - Bulgarian
  u8"Показване на постиженията",

	// 3 - Simplified Chinese
  u8"显示成就",

	// 4 - Traditional Chinese
  u8"顯示成就",

	// 5 - Czech
  u8"Zobrazit úspěchy",

	// 6 - Danish
  u8"Vis præstationer",

	// 7 - Dutch
  u8"Prestaties tonen",

	// 8 - Finnish
  u8"Näytä saavutukset",

	// 9 - French
  u8"Afficher les succès",

	// 10 - German
  u8"Erfolge anzeigen",

	// 11 - Greek
  u8"Εμφάνιση επιτευγμάτων",

	// 12 - Hungarian
  u8"Teljesítmények megjelenítése",

	// 13 - Italian
  u8"Mostra obiettivi",

	// 14 - Japanese
  u8"実績を表示",

	// 15 - Korean
  u8"업적 표시",

	// 16 - Norwegian
  u8"Vis prestasjoner",

	// 17 - Polish
  u8"Pokaż osiągnięcia",

	// 18 - Portuguese
  u8"Mostrar conquistas",

	// 19 - Brazilian Portuguese
  u8"Mostrar conquistas",

	// 20 - Romanian
  u8"Afișează realizările",

	// 21 - Russian
  u8"Показать достижения",

	// 22 - Spanish
  u8"Mostrar logros",

	// 23 - Latin American
  u8"Mostrar logros",

	// 24 - Swedish
  u8"Visa prestationer",

	// 25 - Thai
  u8"แสดงความสำเร็จ",

	// 26 - Turkish
  u8"Başarımları Göster",

	// 27 - Ukrainian
  u8"Показати досягнення",

	// 28 - Vietnamese
  u8"Hiển thị thành tựu",

	// 29 - Croatian
  u8"Prikaži postignuća",
  
  // 30 - Indonesian
  u8"Tampilkan pencapaian",
  

	// 31 - Malay
  u8"Tunjukkan Pencapaian",
};

// C:\Program Files (x86)\Steam\resource\overlay_*.txt
// steam_menu_friends_settings
const char translationSettings[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Settings",

	// 1 - Arabic
  u8"الإعدادات",

	// 2 - Bulgarian
  u8"Настройки",

	// 3 - Simplified Chinese
  u8"设置",

	// 4 - Traditional Chinese
  u8"設定",

	// 5 - Czech
  u8"Nastavení",

	// 6 - Danish
  u8"Indstillinger",

	// 7 - Dutch
  u8"Instellingen",

	// 8 - Finnish
  u8"Asetukset",

	// 9 - French
  u8"Paramètres",

	// 10 - German
  u8"Einstellungen",

	// 11 - Greek
  u8"Ρυθμίσεις",

	// 12 - Hungarian
  u8"Beállítások",

	// 13 - Italian
  u8"Impostazioni",

	// 14 - Japanese
  u8"設定",

	// 15 - Korean
  u8"설정",

	// 16 - Norwegian
  u8"Innstillinger",

	// 17 - Polish
  u8"Ustawienia",

	// 18 - Portuguese
  u8"Definições",

	// 19 - Brazilian Portuguese
  u8"Configurações",

	// 20 - Romanian
  u8"Setări",

	// 21 - Russian
  u8"Настройки",

	// 22 - Spanish
  u8"Configuración",

	// 23 - Latin American
  u8"Configuración",

	// 24 - Swedish
  u8"Inställningar",

	// 25 - Thai
  u8"การตั้งค่า",

	// 26 - Turkish
  u8"Ayarlar",

	// 27 - Ukrainian
  u8"Налаштування",

	// 28 - Vietnamese
  u8"Cài đặt",

	// 29 - Croatian
  u8"Postavke",
  
  // 30 - Indonesian
  u8"Pengaturan",
  

	// 31 - Malay
  u8"Tetapan",
};

const char translationHistory[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"History",

	// 1 - Arabic
  u8"السجل",

	// 2 - Bulgarian
  u8"История",

	// 3 - Simplified Chinese
  u8"历史记录",

	// 4 - Traditional Chinese
  u8"歷史記錄",

	// 5 - Czech
  u8"Historie",

	// 6 - Danish
  u8"Historik",

	// 7 - Dutch
  u8"Geschiedenis",

	// 8 - Finnish
  u8"Historia",

	// 9 - French
  u8"Historique",

	// 10 - German
  u8"Verlauf",

	// 11 - Greek
  u8"Ιστορικό",

	// 12 - Hungarian
  u8"Előzmények",

	// 13 - Italian
  u8"Cronologia",

	// 14 - Japanese
  u8"履歴",

	// 15 - Korean
  u8"기록",

	// 16 - Norwegian
  u8"Historikk",

	// 17 - Polish
  u8"Historia",

	// 18 - Portuguese
  u8"Histórico",

	// 19 - Brazilian Portuguese
  u8"Histórico",

	// 20 - Romanian
  u8"Istoric",

	// 21 - Russian
  u8"История",

	// 22 - Spanish
  u8"Historial",

	// 23 - Latin American
  u8"Historial",

	// 24 - Swedish
  u8"Historik",

	// 25 - Thai
  u8"ประวัติ",

	// 26 - Turkish
  u8"Geçmiş",

	// 27 - Ukrainian
  u8"Історія",

	// 28 - Vietnamese
  u8"Lịch sử",

	// 29 - Croatian
  u8"Povijest",
  
  // 30 - Indonesian
  u8"Riwayat",
  

	// 31 - Malay
  u8"Sejarah",
};

const char translationScreenshots[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Screenshots",

	// 1 - Arabic
  u8"لقطات الشاشة",

	// 2 - Bulgarian
  u8"Екранни снимки",

	// 3 - Simplified Chinese
  u8"截图",

	// 4 - Traditional Chinese
  u8"螢幕擷圖",

	// 5 - Czech
  u8"Snímky obrazovky",

	// 6 - Danish
  u8"Skærmbilleder",

	// 7 - Dutch
  u8"Screenshots",

	// 8 - Finnish
  u8"Kuvakaappaukset",

	// 9 - French
  u8"Captures d'écran",

	// 10 - German
  u8"Screenshots",

	// 11 - Greek
  u8"Στιγμιότυπα οθόνης",

	// 12 - Hungarian
  u8"Képernyőképek",

	// 13 - Italian
  u8"Screenshot",

	// 14 - Japanese
  u8"スクリーンショット",

	// 15 - Korean
  u8"스크린샷",

	// 16 - Norwegian
  u8"Skjermbilder",

	// 17 - Polish
  u8"Zrzuty ekranu",

	// 18 - Portuguese
  u8"Capturas de ecrã",

	// 19 - Brazilian Portuguese
  u8"Capturas de tela",

	// 20 - Romanian
  u8"Capturi de ecran",

	// 21 - Russian
  u8"Снимки экрана",

	// 22 - Spanish
  u8"Capturas de pantalla",

	// 23 - Latin American
  u8"Capturas de pantalla",

	// 24 - Swedish
  u8"Skärmbilder",

	// 25 - Thai
  u8"ภาพหน้าจอ",

	// 26 - Turkish
  u8"Ekran Görüntüleri",

	// 27 - Ukrainian
  u8"Знімки екрана",

	// 28 - Vietnamese
  u8"Ảnh chụp màn hình",

	// 29 - Croatian
  u8"Snimke zaslona",
  
  // 30 - Indonesian
  u8"Tangkapan layar",
  

	// 31 - Malay
  u8"Syot Layar",
};

// C:\Program Files (x86)\Steam\resource\overlay_*.txt
// steam_menu_friends_view
const char translationFriends[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Friends",

	// 1 - Arabic
  u8"الأصدقاء",

	// 2 - Bulgarian
  u8"Приятели",

	// 3 - Simplified Chinese
  u8"好友",

	// 4 - Traditional Chinese
  u8"好友",

	// 5 - Czech
  u8"Přátelé",

	// 6 - Danish
  u8"Venner",

	// 7 - Dutch
  u8"Vrienden",

	// 8 - Finnish
  u8"Kaverit",

	// 9 - French
  u8"Contacts",

	// 10 - German
  u8"Freunde",

	// 11 - Greek
  u8"Φίλοι",

	// 12 - Hungarian
  u8"Barátok",

	// 13 - Italian
  u8"Amici",

	// 14 - Japanese
  u8"フレンド",

	// 15 - Korean
  u8"친구",

	// 16 - Norwegian
  u8"Venner",

	// 17 - Polish
  u8"Znajomi",

	// 18 - Portuguese
  u8"Amigos",

	// 19 - Brazilian Portuguese
  u8"Amigos",

	// 20 - Romanian
  u8"Prieteni",

	// 21 - Russian
  u8"Друзья",

	// 22 - Spanish
  u8"Amigos",

	// 23 - Latin American
  u8"Amigos",

	// 24 - Swedish
  u8"Vänner",

	// 25 - Thai
  u8"เพื่อน",

	// 26 - Turkish
  u8"Arkadaşlar",

	// 27 - Ukrainian
  u8"Друзі",

	// 28 - Vietnamese
  u8"Bạn bè",

	// 29 - Croatian
  u8"Prijatelji",
  
  // 30 - Indonesian
  u8"Teman",


	// 31 - Malay
  u8"Rakan",
};

const char translationNoNotification[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"No notifications yet",

	// 1 - Arabic
  u8"لا توجد إشعارات بعد",

	// 2 - Bulgarian
  u8"Все още няма известия",

	// 3 - Simplified Chinese
  u8"暂无通知",

	// 4 - Traditional Chinese
  u8"目前尚無通知",

	// 5 - Czech
  u8"Zatím žádná oznámení",

	// 6 - Danish
  u8"Ingen notifikationer endnu",

	// 7 - Dutch
  u8"Nog geen meldingen",

	// 8 - Finnish
  u8"Ei ilmoituksia vielä",

	// 9 - French
  u8"Aucune notification pour le moment",

	// 10 - German
  u8"Noch keine Benachrichtigungen",

	// 11 - Greek
  u8"Δεν υπάρχουν ακόμη ειδοποιήσεις",

	// 12 - Hungarian
  u8"Még nincsenek értesítések",

	// 13 - Italian
  u8"Ancora nessuna notifica",

	// 14 - Japanese
  u8"通知はまだありません",

	// 15 - Korean
  u8"아직 알림이 없습니다",

	// 16 - Norwegian
  u8"Ingen varsler ennå",

	// 17 - Polish
  u8"Brak powiadomień",

	// 18 - Portuguese
  u8"Ainda não há notificações",

	// 19 - Brazilian Portuguese
  u8"Ainda não há notificações",

	// 20 - Romanian
  u8"Încă nu există notificări",

	// 21 - Russian
  u8"Уведомлений пока нет",

	// 22 - Spanish
  u8"Aún no hay notificaciones",

	// 23 - Latin American
  u8"Aún no hay notificaciones",

	// 24 - Swedish
  u8"Inga aviseringar ännu",

	// 25 - Thai
  u8"ยังไม่มีการแจ้งเตือน",

	// 26 - Turkish
  u8"Henüz bildirim yok",

	// 27 - Ukrainian
  u8"Сповіщень ще немає",

	// 28 - Vietnamese
  u8"Chưa có thông báo",

	// 29 - Croatian
  u8"Još nema obavijesti",
  
  // 30 - Indonesian
  u8"Belum ada notifikasi",


	// 31 - Malay
  u8"Belum ada pemberitahuan",
};

const char translationClearAll[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Clear All",

	// 1 - Arabic
  u8"مسح الكل",

	// 2 - Bulgarian
  u8"Изчистване на всички",

	// 3 - Simplified Chinese
  u8"清除所有通知",

	// 4 - Traditional Chinese
  u8"清除所有通知",

	// 5 - Czech
  u8"Vše vymazat",

	// 6 - Danish
  u8"Ryd alle",

	// 7 - Dutch
  u8"Alles wissen",

	// 8 - Finnish
  u8"Tyhjennä kaikki",

	// 9 - French
  u8"Tout effacer",

	// 10 - German
  u8"Alle löschen",

	// 11 - Greek
  u8"Εκκαθάριση όλων",

	// 12 - Hungarian
  u8"Összes törlése",

	// 13 - Italian
  u8"Cancella tutto",

	// 14 - Japanese
  u8"すべてクリア",

	// 15 - Korean
  u8"모두 지우기",

	// 16 - Norwegian
  u8"Tøm alle",

	// 17 - Polish
  u8"Wyczyść wszystko",

	// 18 - Portuguese
  u8"Limpar tudo",

	// 19 - Brazilian Portuguese
  u8"Limpar tudo",

	// 20 - Romanian
  u8"Șterge tot",

	// 21 - Russian
  u8"Очистить всё",

	// 22 - Spanish
  u8"Borrar todo",

	// 23 - Latin American
  u8"Borrar todo",

	// 24 - Swedish
  u8"Rensa alla",

	// 25 - Thai
  u8"ล้างทั้งหมด",

	// 26 - Turkish
  u8"Hepsini Temizle",

	// 27 - Ukrainian
  u8"Очистити все",

	// 28 - Vietnamese
  u8"Xóa tất cả",

	// 29 - Croatian
  u8"Obriši sve",
  
  // 30 - Indonesian
  u8"Hapus semua",


	// 31 - Malay
  u8"Kosongkan Semua",
};

const char translationHistoryChat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Chat",

	// 1 - Arabic
  u8"الدردشة",

	// 2 - Bulgarian
  u8"Чат",

	// 3 - Simplified Chinese
  u8"聊天",

	// 4 - Traditional Chinese
  u8"聊天",

	// 5 - Czech
  u8"Chat",

	// 6 - Danish
  u8"Chat",

	// 7 - Dutch
  u8"Chat",

	// 8 - Finnish
  u8"Chat",

	// 9 - French
  u8"Chat",

	// 10 - German
  u8"Chat",

	// 11 - Greek
  u8"Συνομιλία",

	// 12 - Hungarian
  u8"Csevegés",

	// 13 - Italian
  u8"Chat",

	// 14 - Japanese
  u8"チャット",

	// 15 - Korean
  u8"채팅",

	// 16 - Norwegian
  u8"Chat",

	// 17 - Polish
  u8"Czat",

	// 18 - Portuguese
  u8"Chat",

	// 19 - Brazilian Portuguese
  u8"Chat",

	// 20 - Romanian
  u8"Chat",

	// 21 - Russian
  u8"Чат",

	// 22 - Spanish
  u8"Chat",

	// 23 - Latin American
  u8"Chat",

	// 24 - Swedish
  u8"Chatt",

	// 25 - Thai
  u8"แชท",

	// 26 - Turkish
  u8"Shobet",

	// 27 - Ukrainian
  u8"Чат",

	// 28 - Vietnamese
  u8"Trò chuyện",

	// 29 - Croatian
  u8"Chat",
  
  // 30 - Indonesian
  u8"Obrolan",


	// 31 - Malay
  u8"Sembang",
};

const char translationHistoryInvite[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Invite",

	// 1 - Arabic
  u8"دعوة",

	// 2 - Bulgarian
  u8"Покана",

	// 3 - Simplified Chinese
  u8"邀请",

	// 4 - Traditional Chinese
  u8"邀請",

	// 5 - Czech
  u8"Pozvánka",

	// 6 - Danish
  u8"Invitation",

	// 7 - Dutch
  u8"Uitnodiging",

	// 8 - Finnish
  u8"Kutsu",

	// 9 - French
  u8"Inviter",

	// 10 - German
  u8"Einladung",

	// 11 - Greek
  u8"Πρόσκληση",

	// 12 - Hungarian
  u8"Meghívó",

	// 13 - Italian
  u8"Invito",

	// 14 - Japanese
  u8"招待",

	// 15 - Korean
  u8"초대",

	// 16 - Norwegian
  u8"Invitasjon",

	// 17 - Polish
  u8"Zaproszenie",

	// 18 - Portuguese
  u8"Convite",

	// 19 - Brazilian Portuguese
  u8"Convite",

	// 20 - Romanian
  u8"Invitație",

	// 21 - Russian
  u8"Пригласить",

	// 22 - Spanish
  u8"Invitación",

	// 23 - Latin American
  u8"Invitación",

	// 24 - Swedish
  u8"Inbjudan",

	// 25 - Thai
  u8"คำเชิญ",

	// 26 - Turkish
  u8"Davet",

	// 27 - Ukrainian
  u8"Запрошення",

	// 28 - Vietnamese
  u8"Lời mời",

	// 29 - Croatian
  u8"Pozivnica",
  
  // 30 - Indonesian
  u8"Undangan",


	// 31 - Malay
  u8"Jemput",
};

const char translationHistoryAchievement[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Achievement",

	// 1 - Arabic
  u8"إنجاز",

	// 2 - Bulgarian
  u8"Постижение",

	// 3 - Simplified Chinese
  u8"成就",

	// 4 - Traditional Chinese
  u8"成就",

	// 5 - Czech
  u8"Úspěch",

	// 6 - Danish
  u8"Præstation",

	// 7 - Dutch
  u8"Prestatie",

	// 8 - Finnish
  u8"Saavutus",

	// 9 - French
  u8"Succès",

	// 10 - German
  u8"Erfolg",

	// 11 - Greek
  u8"Επίτευγμα",

	// 12 - Hungarian
  u8"Teljesítmény",

	// 13 - Italian
  u8"Obiettivo",

	// 14 - Japanese
  u8"実績",

	// 15 - Korean
  u8"업적",

	// 16 - Norwegian
  u8"Prestasjon",

	// 17 - Polish
  u8"Osiągnięcie",

	// 18 - Portuguese
  u8"Conquista",

	// 19 - Brazilian Portuguese
  u8"Conquista",

	// 20 - Romanian
  u8"Realizare",

	// 21 - Russian
  u8"Достижение",

	// 22 - Spanish
  u8"Logro",

	// 23 - Latin American
  u8"Logro",

	// 24 - Swedish
  u8"Prestation",

	// 25 - Thai
  u8"ความสำเร็จ",

	// 26 - Turkish
  u8"Başarım",

	// 27 - Ukrainian
  u8"Досягнення",

	// 28 - Vietnamese
  u8"Thành tựu",

	// 29 - Croatian
  u8"Postignuće",
  
  // 30 - Indonesian
  u8"Pencapaian",


	// 31 - Malay
  u8"Pencapaian",
};

const char translationHistoryProgress[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Progress",

	// 1 - Arabic
  u8"التقدم",

	// 2 - Bulgarian
  u8"Напредък",

	// 3 - Simplified Chinese
  u8"进度",

	// 4 - Traditional Chinese
  u8"進度",

	// 5 - Czech
  u8"Pokrok",

	// 6 - Danish
  u8"Fremgang",

	// 7 - Dutch
  u8"Voortgang",

	// 8 - Finnish
  u8"Edistyminen",

	// 9 - French
  u8"Progression",

	// 10 - German
  u8"Fortschritt",

	// 11 - Greek
  u8"Πρόοδος",

	// 12 - Hungarian
  u8"Haladás",

	// 13 - Italian
  u8"Progresso",

	// 14 - Japanese
  u8"進行状況",

	// 15 - Korean
  u8"진행률",

	// 16 - Norwegian
  u8"Fremdrift",

	// 17 - Polish
  u8"Postęp",

	// 18 - Portuguese
  u8"Progresso",

	// 19 - Brazilian Portuguese
  u8"Progresso",

	// 20 - Romanian
  u8"Progres",

	// 21 - Russian
  u8"Прогресс",

	// 22 - Spanish
  u8"Progreso",

	// 23 - Latin American
  u8"Progreso",

	// 24 - Swedish
  u8"Framsteg",

	// 25 - Thai
  u8"ความคืบหน้า",

	// 26 - Turkish
  u8"Başarım İlerlemesi",

	// 27 - Ukrainian
  u8"Прогрес",

	// 28 - Vietnamese
  u8"Tiến độ",

	// 29 - Croatian
  u8"Napredak",
  
  // 30 - Indonesian
  u8"Kemajuan",


	// 31 - Malay
  u8"Kemajuan",
};

const char translationHistoryAutoInvite[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Auto-Invite",

	// 1 - Arabic
  u8"دعوة تلقائية",

	// 2 - Bulgarian
  u8"Автоматична покана",

	// 3 - Simplified Chinese
  u8"自动邀请",

	// 4 - Traditional Chinese
  u8"自動邀請",

	// 5 - Czech
  u8"Automatická pozvánka",

	// 6 - Danish
  u8"Autoinvitation",

	// 7 - Dutch
  u8"Automatische uitnodiging",

	// 8 - Finnish
  u8"Automaattikutsu",

	// 9 - French
  u8"Invitation automatique",

	// 10 - German
  u8"Auto-Einladung",

	// 11 - Greek
  u8"Αυτόματη πρόσκληση",

	// 12 - Hungarian
  u8"Automatikus meghívó",

	// 13 - Italian
  u8"Invito automatico",

	// 14 - Japanese
  u8"自動招待",

	// 15 - Korean
  u8"자동 초대",

	// 16 - Norwegian
  u8"Autoinvitasjon",

	// 17 - Polish
  u8"Automatyczne zaproszenie",

	// 18 - Portuguese
  u8"Convite automático",

	// 19 - Brazilian Portuguese
  u8"Convite automático",

	// 20 - Romanian
  u8"Invitație automată",

	// 21 - Russian
  u8"Авто-приглашение",

	// 22 - Spanish
  u8"Invitación automática",

	// 23 - Latin American
  u8"Invitación automática",

	// 24 - Swedish
  u8"Automatisk inbjudan",

	// 25 - Thai
  u8"เชิญอัตโนมัติ",

	// 26 - Turkish
  u8"Oto-Davet",

	// 27 - Ukrainian
  u8"Автоматичне запрошення",

	// 28 - Vietnamese
  u8"Mời tự động",

	// 29 - Croatian
  u8"Automatska pozivnica",
  
  // 30 - Indonesian
  u8"Undangan otomatis",


	// 31 - Malay
  u8"Jemputan Automatik",
};

const char translationHistoryScreenshot[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Screenshot",

	// 1 - Arabic
  u8"لقطة شاشة",

	// 2 - Bulgarian
  u8"Екранна снимка",

	// 3 - Simplified Chinese
  u8"截图",

	// 4 - Traditional Chinese
  u8"螢幕擷圖",

	// 5 - Czech
  u8"Snímek obrazovky",

	// 6 - Danish
  u8"Skærmbillede",

	// 7 - Dutch
  u8"Screenshot",

	// 8 - Finnish
  u8"Kuvakaappaus",

	// 9 - French
  u8"Capture d'écran",

	// 10 - German
  u8"Screenshot",

	// 11 - Greek
  u8"Στιγμιότυπο οθόνης",

	// 12 - Hungarian
  u8"Képernyőkép",

	// 13 - Italian
  u8"Screenshot",

	// 14 - Japanese
  u8"スクリーンショット",

	// 15 - Korean
  u8"스크린샷",

	// 16 - Norwegian
  u8"Skjermbilde",

	// 17 - Polish
  u8"Zrzut ekranu",

	// 18 - Portuguese
  u8"Captura de ecrã",

	// 19 - Brazilian Portuguese
  u8"Captura de tela",

	// 20 - Romanian
  u8"Captură de ecran",

	// 21 - Russian
  u8"Снимок экрана",

	// 22 - Spanish
  u8"Captura de pantalla",

	// 23 - Latin American
  u8"Captura de pantalla",

	// 24 - Swedish
  u8"Skärmbild",

	// 25 - Thai
  u8"ภาพหน้าจอ",

	// 26 - Turkish
  u8"Ekran Görüntüsü",

	// 27 - Ukrainian
  u8"Знімок екрана",

	// 28 - Vietnamese
  u8"Ảnh chụp màn hình",

	// 29 - Croatian
  u8"Snimka zaslona",
  
  // 30 - Indonesian
  u8"Tangkapan layar",


	// 31 - Malay
  u8"Syot Layar",
};

const char translationShow[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Show",

	// 1 - Arabic
  u8"عرض",

	// 2 - Bulgarian
  u8"Показване",

	// 3 - Simplified Chinese
  u8"显示",

	// 4 - Traditional Chinese
  u8"顯示",

	// 5 - Czech
  u8"Zobrazit",

	// 6 - Danish
  u8"Vis",

	// 7 - Dutch
  u8"Tonen",

	// 8 - Finnish
  u8"Näytä",

	// 9 - French
  u8"Afficher",

	// 10 - German
  u8"Anzeigen",

	// 11 - Greek
  u8"Εμφάνιση",

	// 12 - Hungarian
  u8"Megjelenítés",

	// 13 - Italian
  u8"Mostra",

	// 14 - Japanese
  u8"表示",

	// 15 - Korean
  u8"표시",

	// 16 - Norwegian
  u8"Vis",

	// 17 - Polish
  u8"Pokaż",

	// 18 - Portuguese
  u8"Mostrar",

	// 19 - Brazilian Portuguese
  u8"Mostrar",

	// 20 - Romanian
  u8"Afișează",

	// 21 - Russian
  u8"Показать",

	// 22 - Spanish
  u8"Mostrar",

	// 23 - Latin American
  u8"Mostrar",

	// 24 - Swedish
  u8"Visa",

	// 25 - Thai
  u8"แสดง",

	// 26 - Turkish
  u8"Göster",

	// 27 - Ukrainian
  u8"Показати",

	// 28 - Vietnamese
  u8"Hiển thị",

	// 29 - Croatian
  u8"Prikaži",
  
  // 30 - Indonesian
  u8"Tampilkan",


	// 31 - Malay
  u8"Tunjuk",
};

const char translationUnlocked[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Unlocked",

	// 1 - Arabic
  u8"تم الفتح",

	// 2 - Bulgarian
  u8"Отключено",

	// 3 - Simplified Chinese
  u8"已解锁",

	// 4 - Traditional Chinese
  u8"已解鎖",

	// 5 - Czech
  u8"Odemčeno",

	// 6 - Danish
  u8"Låst op",

	// 7 - Dutch
  u8"Ontgrendeld",

	// 8 - Finnish
  u8"Avattu",

	// 9 - French
  u8"Déverrouillé",

	// 10 - German
  u8"Freigeschaltet",

	// 11 - Greek
  u8"Ξεκλειδώθηκε",

	// 12 - Hungarian
  u8"Feloldva",

	// 13 - Italian
  u8"Sbloccato",

	// 14 - Japanese
  u8"解除",

	// 15 - Korean
  u8"잠금 해제됨",

	// 16 - Norwegian
  u8"Låst opp",

	// 17 - Polish
  u8"Odblokowano",

	// 18 - Portuguese
  u8"Desbloqueado",

	// 19 - Brazilian Portuguese
  u8"Desbloqueado",

	// 20 - Romanian
  u8"Deblocat",

	// 21 - Russian
  u8"Разблокировано",

	// 22 - Spanish
  u8"Desbloqueado",

	// 23 - Latin American
  u8"Desbloqueado",

	// 24 - Swedish
  u8"Upplåst",

	// 25 - Thai
  u8"ปลดล็อกแล้ว",

	// 26 - Turkish
  u8"Kazanılmış Başarımlar",

	// 27 - Ukrainian
  u8"Розблоковано",

	// 28 - Vietnamese
  u8"Đã mở khóa",

	// 29 - Croatian
  u8"Otključano",
  
  // 30 - Indonesian
  u8"Terbuka",


	// 31 - Malay
  u8"Dibuka",
};

const char translationNoUnlockedAchievements[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"No achievements unlocked yet",

	// 1 - Arabic
  u8"لا توجد إنجازات مفتوحة بعد",

	// 2 - Bulgarian
  u8"Все още няма отключени постижения",

	// 3 - Simplified Chinese
  u8"暂无已解锁成就",

	// 4 - Traditional Chinese
  u8"尚未解鎖任何成就",

	// 5 - Czech
  u8"Zatím žádné odemčené úspěchy",

	// 6 - Danish
  u8"Ingen præstationer låst op endnu",

	// 7 - Dutch
  u8"Nog geen prestaties ontgrendeld",

	// 8 - Finnish
  u8"Ei avattuja saavutuksia vielä",

	// 9 - French
  u8"Aucun succès n'a encore été débloqué",

	// 10 - German
  u8"Noch keine Erfolge freigeschaltet",

	// 11 - Greek
  u8"Δεν υπάρχουν ακόμη ξεκλειδωμένα επιτεύγματα",

	// 12 - Hungarian
  u8"Még nincs feloldott teljesítmény",

	// 13 - Italian
  u8"Ancora nessun obiettivo sbloccato",

	// 14 - Japanese
  u8"まだ解除した実績はありません",

	// 15 - Korean
  u8"아직 잠금 해제한 업적이 없습니다",

	// 16 - Norwegian
  u8"Ingen prestasjoner låst opp ennå",

	// 17 - Polish
  u8"Brak odblokowanych osiągnięć",

	// 18 - Portuguese
  u8"Ainda não há conquistas desbloqueadas",

	// 19 - Brazilian Portuguese
  u8"Ainda não há conquistas desbloqueadas",

	// 20 - Romanian
  u8"Încă nu ai deblocat realizări",

	// 21 - Russian
  u8"Достижения пока не получены",

	// 22 - Spanish
  u8"Aún no hay logros desbloqueados",

	// 23 - Latin American
  u8"Aún no hay logros desbloqueados",

	// 24 - Swedish
  u8"Inga prestationer upplåsta ännu",

	// 25 - Thai
  u8"ยังไม่มีความสำเร็จที่ปลดล็อก",

	// 26 - Turkish
  u8"Henüz hiçbir başarım kazanılmadı",

	// 27 - Ukrainian
  u8"Ще немає розблокованих досягнень",

	// 28 - Vietnamese
  u8"Chưa có thành tựu nào được mở khóa",

	// 29 - Croatian
  u8"Još nema otključanih postignuća",
  
  // 30 - Indonesian
  u8"Belum ada pencapaian yang terbuka",


	// 31 - Malay
  u8"Belum ada pencapaian dibuka",
};

const char translationLocked[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Locked",

	// 1 - Arabic
  u8"مقفل",

	// 2 - Bulgarian
  u8"Заключено",

	// 3 - Simplified Chinese
  u8"未解锁",

	// 4 - Traditional Chinese
  u8"未解鎖",

	// 5 - Czech
  u8"Uzamčeno",

	// 6 - Danish
  u8"Låst",

	// 7 - Dutch
  u8"Vergrendeld",

	// 8 - Finnish
  u8"Lukittu",

	// 9 - French
  u8"Verrouillé",

	// 10 - German
  u8"Gesperrt",

	// 11 - Greek
  u8"Κλειδωμένο",

	// 12 - Hungarian
  u8"Zárolva",

	// 13 - Italian
  u8"Bloccato",

	// 14 - Japanese
  u8"ロック",

	// 15 - Korean
  u8"잠김",

	// 16 - Norwegian
  u8"Låst",

	// 17 - Polish
  u8"Zablokowano",

	// 18 - Portuguese
  u8"Bloqueado",

	// 19 - Brazilian Portuguese
  u8"Bloqueado",

	// 20 - Romanian
  u8"Blocat",

	// 21 - Russian
  u8"Заблокировано",

	// 22 - Spanish
  u8"Bloqueado",

	// 23 - Latin American
  u8"Bloqueado",

	// 24 - Swedish
  u8"Låst",

	// 25 - Thai
  u8"ล็อกอยู่",

	// 26 - Turkish
  u8"Kazanılmamış Başarımlar",

	// 27 - Ukrainian
  u8"Заблоковано",

	// 28 - Vietnamese
  u8"Đã khóa",

	// 29 - Croatian
  u8"Zaključano",
  
  // 30 - Indonesian
  u8"Terkunci",


	// 31 - Malay
  u8"Dikunci",
};

const char translationAllAchievementsUnlocked[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"All achievements unlocked!",

	// 1 - Arabic
  u8"تم فتح جميع الإنجازات!",

	// 2 - Bulgarian
  u8"Всички постижения са отключени!",

	// 3 - Simplified Chinese
  u8"已解锁所有成就！",

	// 4 - Traditional Chinese
  u8"已解鎖所有成就！",

	// 5 - Czech
  u8"Všechny úspěchy odemčeny!",

	// 6 - Danish
  u8"Alle præstationer låst op!",

	// 7 - Dutch
  u8"Alle prestaties ontgrendeld!",

	// 8 - Finnish
  u8"Kaikki saavutukset avattu!",

	// 9 - French
  u8"Tous les succès ont été débloqués !",

	// 10 - German
  u8"Alle Erfolge freigeschaltet!",

	// 11 - Greek
  u8"Όλα τα επιτεύγματα ξεκλειδώθηκαν!",

	// 12 - Hungarian
  u8"Minden teljesítmény feloldva!",

	// 13 - Italian
  u8"Tutti gli obiettivi sbloccati!",

	// 14 - Japanese
  u8"すべての実績を解除しました！",

	// 15 - Korean
  u8"모든 업적을 잠금 해제했습니다!",

	// 16 - Norwegian
  u8"Alle prestasjoner låst opp!",

	// 17 - Polish
  u8"Wszystkie osiągnięcia odblokowane!",

	// 18 - Portuguese
  u8"Todas as conquistas desbloqueadas!",

	// 19 - Brazilian Portuguese
  u8"Todas as conquistas desbloqueadas!",

	// 20 - Romanian
  u8"Toate realizările au fost deblocate!",

	// 21 - Russian
  u8"Все достижения получены!",

	// 22 - Spanish
  u8"¡Todos los logros desbloqueados!",

	// 23 - Latin American
  u8"¡Todos los logros desbloqueados!",

	// 24 - Swedish
  u8"Alla prestationer upplåsta!",

	// 25 - Thai
  u8"ปลดล็อกความสำเร็จทั้งหมดแล้ว!",

	// 26 - Turkish
  u8"Tüm başarılar kazanıldı!",

	// 27 - Ukrainian
  u8"Усі досягнення розблоковано!",

	// 28 - Vietnamese
  u8"Đã mở khóa tất cả thành tựu!",

	// 29 - Croatian
  u8"Sva postignuća otključana!",
  
  // 30 - Indonesian
  u8"Semua pencapaian telah terbuka!",


	// 31 - Malay
  u8"Semua pencapaian telah dibuka!",
};

const char translationAchievementWindow[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Achievement Window",

	// 1 - Arabic
  u8"نافذة الإنجازات",

	// 2 - Bulgarian
  u8"Прозорец на постиженията",

	// 3 - Simplified Chinese
  u8"成就窗口",

	// 4 - Traditional Chinese
  u8"成就視窗",

	// 5 - Czech
  u8"Okno úspěchů",

	// 6 - Danish
  u8"Præstationsvindue",

	// 7 - Dutch
  u8"Prestatievenster",

	// 8 - Finnish
  u8"Saavutusikkuna",

	// 9 - French
  u8"Fenêtre des succès",

	// 10 - German
  u8"Erfolgsfenster",

	// 11 - Greek
  u8"Παράθυρο επιτευγμάτων",

	// 12 - Hungarian
  u8"Teljesítmények ablaka",

	// 13 - Italian
  u8"Finestra obiettivi",

	// 14 - Japanese
  u8"実績ウィンドウ",

	// 15 - Korean
  u8"업적 창",

	// 16 - Norwegian
  u8"Prestasjonsvindu",

	// 17 - Polish
  u8"Okno osiągnięć",

	// 18 - Portuguese
  u8"Janela de conquistas",

	// 19 - Brazilian Portuguese
  u8"Janela de conquistas",

	// 20 - Romanian
  u8"Fereastra realizărilor",

	// 21 - Russian
  u8"Окно достижений",

	// 22 - Spanish
  u8"Ventana de logros",

	// 23 - Latin American
  u8"Ventana de logros",

	// 24 - Swedish
  u8"Prestationsfönster",

	// 25 - Thai
  u8"หน้าต่างความสำเร็จ",

	// 26 - Turkish
  u8"Başarım Penceresi",

	// 27 - Ukrainian
  u8"Вікно досягнень",

	// 28 - Vietnamese
  u8"Cửa sổ thành tựu",

	// 29 - Croatian
  u8"Prozor postignuća",
  
  // 30 - Indonesian
  u8"Jendela pencapaian",
  

	// 31 - Malay
  u8"Tetingkap Pencapaian",
};

const char translationListOfAchievements[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"List of achievements",

	// 1 - Arabic
  u8"قائمة الإنجازات",

	// 2 - Bulgarian
  u8"Списък на постиженията",

	// 3 - Simplified Chinese
  u8"成就列表",

	// 4 - Traditional Chinese
  u8"成就列表",

	// 5 - Czech
  u8"Seznam úspěchů",

	// 6 - Danish
  u8"Liste over præstationer",

	// 7 - Dutch
  u8"Lijst met prestaties",

	// 8 - Finnish
  u8"Saavutusluettelo",

	// 9 - French
  u8"Liste des succès",

	// 10 - German
  u8"Liste der Erfolge",

	// 11 - Greek
  u8"Λίστα επιτευγμάτων",

	// 12 - Hungarian
  u8"Teljesítmények listája",

	// 13 - Italian
  u8"Elenco obiettivi",

	// 14 - Japanese
  u8"実績一覧",

	// 15 - Korean
  u8"업적 목록",

	// 16 - Norwegian
  u8"Liste over prestasjoner",

	// 17 - Polish
  u8"Lista osiągnięć",

	// 18 - Portuguese
  u8"Lista de conquistas",

	// 19 - Brazilian Portuguese
  u8"Lista de conquistas",

	// 20 - Romanian
  u8"Lista realizărilor",

	// 21 - Russian
  u8"Список достижений",

	// 22 - Spanish
  u8"Lista de logros",

	// 23 - Latin American
  u8"Lista de logros",

	// 24 - Swedish
  u8"Lista över prestationer",

	// 25 - Thai
  u8"รายการความสำเร็จ",

	// 26 - Turkish
  u8"Başarımların Listesi",

	// 27 - Ukrainian
  u8"Список досягнень",

	// 28 - Vietnamese
  u8"Danh sách thành tựu",

	// 29 - Croatian
  u8"Popis postignuća",
  
  // 30 - Indonesian
  u8"Daftar pencapaian",
  

	// 31 - Malay
  u8"Senarai pencapaian",
};

const char translationAchievements[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Achievements",

	// 1 - Arabic
  u8"الإنجازات",

	// 2 - Bulgarian
  u8"Постижения",

	// 3 - Simplified Chinese
  u8"成就",

	// 4 - Traditional Chinese
  u8"成就",

	// 5 - Czech
  u8"Úspěchy",

	// 6 - Danish
  u8"Præstationer",

	// 7 - Dutch
  u8"Prestaties",

	// 8 - Finnish
  u8"Saavutukset",

	// 9 - French
  u8"Succès",

	// 10 - German
  u8"Erfolge",

	// 11 - Greek
  u8"Επιτεύγματα",

	// 12 - Hungarian
  u8"Teljesítmények",

	// 13 - Italian
  u8"Obiettivi",

	// 14 - Japanese
  u8"実績",

	// 15 - Korean
  u8"업적",

	// 16 - Norwegian
  u8"Prestasjoner",

	// 17 - Polish
  u8"Osiągnięcia",

	// 18 - Portuguese
  u8"Conquistas",

	// 19 - Brazilian Portuguese
  u8"Conquistas",

	// 20 - Romanian
  u8"Realizări",

	// 21 - Russian
  u8"Достижения",

	// 22 - Spanish
  u8"Logros",

	// 23 - Latin American
  u8"Logros",

	// 24 - Swedish
  u8"Prestationer",

	// 25 - Thai
  u8"ความสำเร็จ",

	// 26 - Turkish
  u8"Başarımlar",

	// 27 - Ukrainian
  u8"Досягнення",

	// 28 - Vietnamese
  u8"Thành tựu",

	// 29 - Croatian
  u8"Postignuća",
  
  // 30 - Indonesian
  u8"Pencapaian",
  

	// 31 - Malay
  u8"Pencapaian",
};

const char translationHiddenAchievement[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Hidden Achievement",

	// 1 - Arabic
  u8"إنجاز مخفي",

	// 2 - Bulgarian
  u8"Скрито постижение",

	// 3 - Simplified Chinese
  u8"隐藏成就",

	// 4 - Traditional Chinese
  u8"隱藏成就",

	// 5 - Czech
  u8"Skrytý úspěch",

	// 6 - Danish
  u8"Skjult præstation",

	// 7 - Dutch
  u8"Verborgen prestatie",

	// 8 - Finnish
  u8"Piilotettu saavutus",

	// 9 - French
  u8"Succès caché",

	// 10 - German
  u8"Versteckter Erfolg",

	// 11 - Greek
  u8"Κρυφό επίτευγμα",

	// 12 - Hungarian
  u8"Rejtett teljesítmény",

	// 13 - Italian
  u8"Obiettivo segreto",

	// 14 - Japanese
  u8"隠し実績",

	// 15 - Korean
  u8"숨겨진 업적",

	// 16 - Norwegian
  u8"Skjult prestasjon",

	// 17 - Polish
  u8"Ukryte osiągnięcie",

	// 18 - Portuguese
  u8"Conquista oculta",

	// 19 - Brazilian Portuguese
  u8"Conquista oculta",

	// 20 - Romanian
  u8"Realizare ascunsă",

	// 21 - Russian
  u8"Скрытое достижение",

	// 22 - Spanish
  u8"Logro oculto",

	// 23 - Latin American
  u8"Logro oculto",

	// 24 - Swedish
  u8"Dold prestation",

	// 25 - Thai
  u8"ความสำเร็จที่ซ่อนอยู่",

	// 26 - Turkish
  u8"Gizli Başarım",

	// 27 - Ukrainian
  u8"Приховане досягнення",

	// 28 - Vietnamese
  u8"Thành tựu ẩn",

	// 29 - Croatian
  u8"Skriveno postignuće",

  // 30 - Indonesian
  u8"Pencapaian tersembunyi",
  

	// 31 - Malay
  u8"Pencapaian Tersembunyi",
};

const char translationAchievedOn[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"achieved on %s",

	// 1 - Arabic
  u8"تم تحقيقه في %s",

	// 2 - Bulgarian
  u8"постигнато на %s",

	// 3 - Simplified Chinese
  u8"获得于 %s",

	// 4 - Traditional Chinese
  u8"獲得於 %s",

	// 5 - Czech
  u8"získáno %s",

	// 6 - Danish
  u8"opnået den %s",

	// 7 - Dutch
  u8"behaald op %s",

	// 8 - Finnish
  u8"saavutettu %s",

	// 9 - French
  u8"obtenu le %s",

	// 10 - German
  u8"erreicht am %s",

	// 11 - Greek
  u8"επιτεύχθηκε στις %s",

	// 12 - Hungarian
  u8"elérve: %s",

	// 13 - Italian
  u8"ottenuto il %s",

	// 14 - Japanese
  u8"%s に達成",

	// 15 - Korean
  u8"%s에 달성",

	// 16 - Norwegian
  u8"oppnådd %s",

	// 17 - Polish
  u8"zdobyte %s",

	// 18 - Portuguese
  u8"conquistado em %s",

	// 19 - Brazilian Portuguese
  u8"conquistado em %s",

	// 20 - Romanian
  u8"obținut la %s",

	// 21 - Russian
  u8"получено %s",

	// 22 - Spanish
  u8"logrado el %s",

	// 23 - Latin American
  u8"logrado el %s",

	// 24 - Swedish
  u8"uppnådd den %s",

	// 25 - Thai
  u8"ได้รับเมื่อ %s",

	// 26 - Turkish
  u8"%s tarihinde kazanıldı",

	// 27 - Ukrainian
  u8"отримано %s",

	// 28 - Vietnamese
  u8"Đạt được vào %s",

	// 29 - Croatian
  u8"ostvareno %s",
  
  // 30 - Indonesian
  u8"dicapai pada %s",
  

	// 31 - Malay
  u8"dicapai pada %s",
};

const char translationNotAchieved[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"not achieved",

	// 1 - Arabic
  u8"لم يتحقق",

	// 2 - Bulgarian
  u8"не е постигнато",

	// 3 - Simplified Chinese
  u8"未获得",

	// 4 - Traditional Chinese
  u8"未獲得",

	// 5 - Czech
  u8"nezískáno",

	// 6 - Danish
  u8"ikke opnået",

	// 7 - Dutch
  u8"niet behaald",

	// 8 - Finnish
  u8"ei saavutettu",

	// 9 - French
  u8"non obtenu",

	// 10 - German
  u8"nicht erreicht",

	// 11 - Greek
  u8"δεν επιτεύχθηκε",

	// 12 - Hungarian
  u8"nem elérve",

	// 13 - Italian
  u8"non ottenuto",

	// 14 - Japanese
  u8"未達成",

	// 15 - Korean
  u8"미달성",

	// 16 - Norwegian
  u8"ikke oppnådd",

	// 17 - Polish
  u8"nie zdobyte",

	// 18 - Portuguese
  u8"não conquistado",

	// 19 - Brazilian Portuguese
  u8"não conquistado",

	// 20 - Romanian
  u8"neobținut",

	// 21 - Russian
  u8"не получено",

	// 22 - Spanish
  u8"no logrado",

	// 23 - Latin American
  u8"no logrado",

	// 24 - Swedish
  u8"inte uppnådd",

	// 25 - Thai
  u8"ยังไม่ได้รับ",

	// 26 - Turkish
  u8"Kazanılmadı",

	// 27 - Ukrainian
  u8"не отримано",

	// 28 - Vietnamese
  u8"Chưa đạt được",

	// 29 - Croatian
  u8"nije ostvareno",
  
  // 30 - Indonesian
  u8"belum dicapai",
  

	// 31 - Malay
  u8"belum dicapai",
};

const char translationGlobalAchievementPercent[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"%.1f%% of all players have this achievement",
	// 1 - Arabic
  u8"%.1f%% من جميع اللاعبين لديهم هذا الإنجاز",
	// 2 - Bulgarian
  u8"%.1f%% от всички играчи имат това постижение",
	// 3 - Simplified Chinese
  u8"%.1f%% 的玩家拥有此成就",
	// 4 - Traditional Chinese
  u8"%.1f%% 的玩家擁有此成就",
	// 5 - Czech
  u8"%.1f%% všech hráčů má tento úspěch",
	// 6 - Danish
  u8"%.1f%% af alle spillere har denne præstation",
	// 7 - Dutch
  u8"%.1f%% van alle spelers heeft deze prestatie",
	// 8 - Finnish
  u8"%.1f%% kaikista pelaajista on saanut tämän saavutuksen",
	// 9 - French
  u8"%.1f%% des joueurs ont ce succès",
	// 10 - German
  u8"%.1f%% aller Spieler haben diesen Erfolg",
	// 11 - Greek
  u8"Το %.1f%% των παικτών έχει αυτό το επίτευγμα",
	// 12 - Hungarian
  u8"A játékosok %.1f%%-a rendelkezik ezzel a teljesítménnyel",
	// 13 - Italian
  u8"%.1f%% di tutti i giocatori ha questo obiettivo",
	// 14 - Japanese
  u8"全プレイヤーの %.1f%% がこの実績を所持",
	// 15 - Korean
  u8"전체 플레이어의 %.1f%%가 이 업적을 보유",
	// 16 - Norwegian
  u8"%.1f%% av alle spillere har denne prestasjonen",
	// 17 - Polish
  u8"%.1f%% wszystkich graczy ma to osiągnięcie",
	// 18 - Portuguese
  u8"%.1f%% de todos os jogadores têm esta conquista",
	// 19 - Brazilian Portuguese
  u8"%.1f%% de todos os jogadores têm esta conquista",
	// 20 - Romanian
  u8"%.1f%% dintre toți jucătorii au această realizare",
	// 21 - Russian
  u8"%.1f%% всех игроков имеют это достижение",
	// 22 - Spanish
  u8"%.1f%% de todos los jugadores tienen este logro",
	// 23 - Latin American
  u8"%.1f%% de todos los jugadores tienen este logro",
	// 24 - Swedish
  u8"%.1f%% av alla spelare har denna prestation",
	// 25 - Thai
  u8"%.1f%% ของผู้เล่นทั้งหมดมีความสำเร็จนี้",
	// 26 - Turkish
  u8"%.1f%% oyuncunun bu başarımı var",
	// 27 - Ukrainian
  u8"%.1f%% усіх гравців мають це досягнення",
	// 28 - Vietnamese
  u8"%.1f%% người chơi có thành tựu này",
	// 29 - Croatian
  u8"%.1f%% svih igrača ima ovo postignuće",
  // 30 - Indonesian
  u8"%.1f%% dari semua pemain memiliki pencapaian ini",

	// 31 - Malay
  u8"%.1f%% daripada semua pemain mempunyai pencapaian ini",
};

const char translationGlobalSettingsWindow[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Global Settings Window",

	// 1 - Arabic
  u8"الإعدادات العامة",

	// 2 - Bulgarian
  u8"Глобални настройки",

	// 3 - Simplified Chinese
  u8"全局设置窗口",

	// 4 - Traditional Chinese
  u8"全域性設定視窗",

	// 5 - Czech
  u8"Globální nastavení",

	// 6 - Danish
  u8"Globale indstillinger",

	// 7 - Dutch
  u8"Globale instellingen",

	// 8 - Finnish
  u8"Yleiset asetukset",

	// 9 - French
  u8"Fenêtre des paramètres globaux",

	// 10 - German
  u8"Globale Einstellungen",

	// 11 - Greek
  u8"Καθολικές ρυθμίσεις",

	// 12 - Hungarian
  u8"Globális beállítások",

	// 13 - Italian
  u8"Finestra impostazioni globali",

	// 14 - Japanese
  u8"グローバル設定",

	// 15 - Korean
  u8"전역 설정",

	// 16 - Norwegian
  u8"Globale innstillinger",

	// 17 - Polish
  u8"Okno ustawień globalnych",

	// 18 - Portuguese
  u8"Janela de definições globais",

	// 19 - Brazilian Portuguese
  u8"Janela de configurações globais",

	// 20 - Romanian
  u8"Setări globale",

	// 21 - Russian
  u8"Окно глобальных настроек",

	// 22 - Spanish
  u8"Ventana de configuración global",

	// 23 - Latin American
  u8"Ventana de configuración global",

	// 24 - Swedish
  u8"Globala inställningar",

	// 25 - Thai
  u8"การตั้งค่าทั้งหมด",

	// 26 - Turkish
  u8"Genel Ayarlar Penceresi",

	// 27 - Ukrainian
  u8"Глобальні налаштування",

	// 28 - Vietnamese
  u8"Cài đặt toàn cục",

	// 29 - Croatian
  u8"Globalne postavke",
  
  // 30 - Indonesian
  u8"Pengaturan global",
  

	// 31 - Malay
  u8"Tetingkap Tetapan Global",
};

const char translationGlobalSettingsWindowDescription[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"These are global emulator settings and will apply to all games.",

	// 1 - Arabic
  u8"هذه إعدادات عامة للمحاكي وتنطبق على جميع الألعاب.",

	// 2 - Bulgarian
  u8"Това са глобални настройки на емулатора и се прилагат за всички игри.",

	// 3 - Simplified Chinese
  u8"这些是会应用到所有游戏的全局模拟器设置。",

	// 4 - Traditional Chinese
  u8"這些是會應用到所有遊戲的全域性模擬器設定。",

	// 5 - Czech
  u8"Toto jsou globální nastavení emulátoru a platí pro všechny hry.",

	// 6 - Danish
  u8"Dette er globale emulatorindstillinger og gælder for alle spil.",

	// 7 - Dutch
  u8"Dit zijn globale emulatorinstellingen en gelden voor alle games.",

	// 8 - Finnish
  u8"Nämä ovat emulaattorin yleisiä asetuksia, ja ne koskevat kaikkia pelejä.",

	// 9 - French
  u8"Ce sont des paramètres globaux de l'émulateur qui s'appliqueront à tous les jeux.",

	// 10 - German
  u8"Dies sind globale Emulator-Einstellungen und gelten für alle Spiele.",

	// 11 - Greek
  u8"Αυτές είναι καθολικές ρυθμίσεις του εξομοιωτή και ισχύουν για όλα τα παιχνίδια.",

	// 12 - Hungarian
  u8"Ezek globális emulátorbeállítások, és minden játékra érvényesek.",

	// 13 - Italian
  u8"Queste sono impostazioni globali dell’emulatore e si applicano a tutti i giochi.",

	// 14 - Japanese
  u8"これはエミュレーターのグローバル設定で、すべてのゲームに適用されます。",

	// 15 - Korean
  u8"이 설정은 에뮬레이터의 전역 설정이며 모든 게임에 적용됩니다.",

	// 16 - Norwegian
  u8"Dette er globale emulatorinnstillinger og gjelder for alle spill.",

	// 17 - Polish
  u8"To są globalne ustawienia emulatora i dotyczą wszystkich gier.",

	// 18 - Portuguese
  u8"Estas são definições globais do emulador e serão aplicadas a todos os jogos.",

	// 19 - Brazilian Portuguese
  u8"Estas são configurações globais do emulador e serão aplicadas a todos os jogos.",

	// 20 - Romanian
  u8"Acestea sunt setări globale ale emulatorului și se aplică tuturor jocurilor.",

	// 21 - Russian
  u8"Это глобальные настройки эмулятора, которые будут применяться ко всем играм.",

	// 22 - Spanish
  u8"Estas son configuraciones globales del emulador y se aplicarán a todos los juegos.",

	// 23 - Latin American
  u8"Estas son configuraciones globales del emulador y se aplicarán a todos los juegos.",

	// 24 - Swedish
  u8"Detta är globala emulatorinställningar och gäller alla spel.",

	// 25 - Thai
  u8"นี่คือการตั้งค่าทั่วไปของอีมูเลเตอร์และมีผลกับทุกเกม",

	// 26 - Turkish
  u8"Bu ayarlar genel öykünücü ayarlarıdır ve tüm oyunlar için geçerli olacaktır.",

	// 27 - Ukrainian
  u8"Це глобальні налаштування емулятора, вони застосовуються до всіх ігор.",

	// 28 - Vietnamese
  u8"Đây là cài đặt toàn cục của trình giả lập và áp dụng cho mọi trò chơi.",

	// 29 - Croatian
  u8"Ovo su globalne postavke emulatora i primjenjuju se na sve igre.",
  
  // 30 - Indonesian
  u8"Ini adalah pengaturan global emulator dan berlaku untuk semua game.",
  

	// 31 - Malay
  u8"Ini ialah tetapan emulator global dan akan digunakan untuk semua permainan.",
};

const char translationUsername[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Username:",

	// 1 - Arabic
  u8"اسم المستخدم:",

	// 2 - Bulgarian
  u8"Потребителско име:",

	// 3 - Simplified Chinese
  u8"用户名：",

	// 4 - Traditional Chinese
  u8"使用者名稱：",

	// 5 - Czech
  u8"Uživatelské jméno:",

	// 6 - Danish
  u8"Brugernavn:",

	// 7 - Dutch
  u8"Gebruikersnaam:",

	// 8 - Finnish
  u8"Käyttäjänimi:",

	// 9 - French
  u8"Nom d'utilisateur :",

	// 10 - German
  u8"Benutzername:",

	// 11 - Greek
  u8"Όνομα χρήστη:",

	// 12 - Hungarian
  u8"Felhasználónév:",

	// 13 - Italian
  u8"Nome utente:",

	// 14 - Japanese
  u8"ユーザー名:",

	// 15 - Korean
  u8"사용자 이름:",

	// 16 - Norwegian
  u8"Brukernavn:",

	// 17 - Polish
  u8"Nazwa użytkownika:",

	// 18 - Portuguese
  u8"Nome de utilizador:",

	// 19 - Brazilian Portuguese
  u8"Nome de usuário:",

	// 20 - Romanian
  u8"Nume utilizator:",

	// 21 - Russian
  u8"Имя пользователя:",

	// 22 - Spanish
  u8"Usuario:",

	// 23 - Latin American
  u8"Usuario:",

	// 24 - Swedish
  u8"Användarnamn:",

	// 25 - Thai
  u8"ชื่อผู้ใช้:",

	// 26 - Turkish
  u8"Kullanıcı Adı:",

	// 27 - Ukrainian
  u8"Ім’я користувача:",

	// 28 - Vietnamese
  u8"Tên người dùng:",

	// 29 - Croatian
  u8"Korisničko ime:",
  
  // 30 - Indonesian
  u8"Nama pengguna:",
  

	// 31 - Malay
  u8"Nama pengguna:",
};

const char translationOverlayLanguage[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Overlay language:",

	// 1 - Arabic
  u8"لغة التراكب:",

	// 2 - Bulgarian
  u8"Език на овърлея:",

	// 3 - Simplified Chinese
  u8"叠加界面语言：",

	// 4 - Traditional Chinese
  u8"覆疊介面語言：",

	// 5 - Czech
  u8"Jazyk overlaye:",

	// 6 - Danish
  u8"Overlay-sprog:",

	// 7 - Dutch
  u8"Overlay-taal:",

	// 8 - Finnish
  u8"Overlayn kieli:",

	// 9 - French
  u8"Langue de l’overlay :",

	// 10 - German
  u8"Overlay-Sprache:",

	// 11 - Greek
  u8"Γλώσσα επικάλυψης:",

	// 12 - Hungarian
  u8"Overlay nyelve:",

	// 13 - Italian
  u8"Lingua dell’overlay:",

	// 14 - Japanese
  u8"オーバーレイの言語:",

	// 15 - Korean
  u8"오버레이 언어:",

	// 16 - Norwegian
  u8"Overlay-språk:",

	// 17 - Polish
  u8"Język nakładki:",

	// 18 - Portuguese
  u8"Idioma da overlay:",

	// 19 - Brazilian Portuguese
  u8"Idioma do overlay:",

	// 20 - Romanian
  u8"Limba overlay-ului:",

	// 21 - Russian
  u8"Язык оверлея:",

	// 22 - Spanish
  u8"Idioma de la superposición:",

	// 23 - Latin American
  u8"Idioma de la superposición:",

	// 24 - Swedish
  u8"Överläggningsspråk:",

	// 25 - Thai
  u8"ภาษาออเวอร์เลย์:",

	// 26 - Turkish
  u8"Kaplama dili:",

	// 27 - Ukrainian
  u8"Мова оверлею:",

	// 28 - Vietnamese
  u8"Ngôn ngữ lớp phủ:",

	// 29 - Croatian
  u8"Jezik overlaya:",
  
  // 30 - Indonesian
  u8"Bahasa overlay:",
  

	// 31 - Malay
  u8"Bahasa overlay:",
};

const char translationSelectedLanguage[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Selected Language: %s",

	// 1 - Arabic
  u8"اللغة المحددة: %s",

	// 2 - Bulgarian
  u8"Избран език: %s",

	// 3 - Simplified Chinese
  u8"选择的语言：%s",

	// 4 - Traditional Chinese
  u8"選擇的語言：%s",

	// 5 - Czech
  u8"Vybraný jazyk: %s",

	// 6 - Danish
  u8"Valgt sprog: %s",

	// 7 - Dutch
  u8"Geselecteerde taal: %s",

	// 8 - Finnish
  u8"Valittu kieli: %s",

	// 9 - French
  u8"Langue sélectionnée : %s",

	// 10 - German
  u8"Ausgewählte Sprache: %s",

	// 11 - Greek
  u8"Επιλεγμένη γλώσσα: %s",

	// 12 - Hungarian
  u8"Kiválasztott nyelv: %s",

	// 13 - Italian
  u8"Lingua selezionata: %s",

	// 14 - Japanese
  u8"選択した言語: %s",

	// 15 - Korean
  u8"선택한 언어: %s",

	// 16 - Norwegian
  u8"Valgt språk: %s",

	// 17 - Polish
  u8"Wybrany język: %s",

	// 18 - Portuguese
  u8"Idioma selecionado: %s",

	// 19 - Brazilian Portuguese
  u8"Idioma selecionado: %s",

	// 20 - Romanian
  u8"Limba selectată: %s",

	// 21 - Russian
  u8"Выбранный язык: %s",

	// 22 - Spanish
  u8"Idioma seleccionado: %s",

	// 23 - Latin American
  u8"Idioma seleccionado: %s",

	// 24 - Swedish
  u8"Valt språk: %s",

	// 25 - Thai
  u8"ภาษาที่เลือก: %s",

	// 26 - Turkish
  u8"Seçilen Dil: %s",

	// 27 - Ukrainian
  u8"Вибрана мова: %s",

	// 28 - Vietnamese
  u8"Ngôn ngữ đã chọn: %s",

	// 29 - Croatian
  u8"Odabrani jezik: %s",
  
  // 30 - Indonesian
  u8"Bahasa yang dipilih: %s",
  

	// 31 - Malay
  u8"Bahasa Dipilih: %s",
};

const char translationOverlayLanguageNote[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Overlay language changes immediately; the game language is set via language in configs.user.ini and may require a restart.",

	// 1 - Arabic
  u8"تتغير لغة التراكب فورًا. تُضبط لغة اللعبة عبر language في configs.user.ini وقد تتطلب إعادة تشغيل اللعبة.",

	// 2 - Bulgarian
  u8"Езикът на овърлея се сменя веднага. Езикът на играта се задава чрез language в configs.user.ini и може да изисква рестартиране на играта.",

	// 3 - Simplified Chinese
  u8"叠加界面语言会立即切换。游戏语言通过 configs.user.ini 中的 language 设置，可能需要重启游戏。",

	// 4 - Traditional Chinese
  u8"覆疊介面語言會立即切換。遊戲語言透過 configs.user.ini 中的 language 設定，可能需要重新啟動遊戲。",

	// 5 - Czech
  u8"Jazyk overlaye se změní okamžitě. Jazyk hry se nastavuje pomocí language v configs.user.ini a může vyžadovat restart hry.",

	// 6 - Danish
  u8"Overlay-sproget skiftes straks. Spillets sprog indstilles via language i configs.user.ini og kan kræve genstart af spillet.",

	// 7 - Dutch
  u8"De overlay-taal wordt onmiddellijk gewijzigd. De speltal wordt ingesteld via language in configs.user.ini en vereist mogelijk een herstart van het spel.",

	// 8 - Finnish
  u8"Overlayn kieli vaihtuu heti. Pelin kieli asetetaan tiedoston configs.user.ini kohdassa language, ja se voi vaatia pelin uudelleenkäynnistyksen.",

	// 9 - French
  u8"La langue de l’overlay change immédiatement. La langue du jeu est définie via language dans configs.user.ini et peut nécessiter un redémarrage du jeu.",

	// 10 - German
  u8"Die Overlay-Sprache wird sofort umgestellt. Die Spielsprache wird über language in configs.user.ini festgelegt und erfordert möglicherweise einen Neustart des Spiels.",

	// 11 - Greek
  u8"Η γλώσσα επικάλυψης αλλάζει αμέσως. Η γλώσσα παιχνιδιού ορίζεται μέσω language στο configs.user.ini και ίσως χρειάζεται επανεκκίνηση.",

	// 12 - Hungarian
  u8"Az overlay nyelve azonnal módosul. A játék nyelve a configs.user.ini fájl language beállításával adható meg, és a játék újraindítását igényelheti.",

	// 13 - Italian
  u8"La lingua dell’overlay cambia subito. La lingua del gioco si imposta tramite language in configs.user.ini e potrebbe richiedere il riavvio del gioco.",

	// 14 - Japanese
  u8"オーバーレイの言語はすぐに切り替わります。ゲームの言語は configs.user.ini の language で設定し、ゲームの再起動が必要な場合があります。",

	// 15 - Korean
  u8"오버레이 언어는 즉시 변경됩니다. 게임 언어는 configs.user.ini의 language에서 설정하며 게임을 다시 시작해야 할 수 있습니다.",

	// 16 - Norwegian
  u8"Overlay-språket endres umiddelbart. Spillets språk angis via language i configs.user.ini og kan kreve at spillet startes på nytt.",

	// 17 - Polish
  u8"Język nakładki zmienia się natychmiast. Język gry ustawia się przez language w configs.user.ini i może wymagać ponownego uruchomienia gry.",

	// 18 - Portuguese
  u8"O idioma da overlay muda imediatamente. O idioma do jogo é definido através de language em configs.user.ini e pode exigir reiniciar o jogo.",

	// 19 - Brazilian Portuguese
  u8"O idioma do overlay muda imediatamente. O idioma do jogo é definido por language em configs.user.ini e pode exigir reiniciar o jogo.",

	// 20 - Romanian
  u8"Limba overlay-ului se schimbă imediat. Limba jocului se stabilește prin language în configs.user.ini și poate necesita repornirea jocului.",

	// 21 - Russian
  u8"Язык оверлея меняется сразу. Язык игры задаётся параметром language в configs.user.ini и может потребовать перезапуска игры.",

	// 22 - Spanish
  u8"El idioma de la superposición cambia de inmediato. El idioma del juego se configura mediante language en configs.user.ini y puede requerir reiniciar el juego.",

	// 23 - Latin American
  u8"El idioma de la superposición cambia de inmediato. El idioma del juego se configura mediante language en configs.user.ini y puede requerir reiniciar el juego.",

	// 24 - Swedish
  u8"Överläggningsspråket ändras omedelbart. Spelets språk ställs in via language i configs.user.ini och kan kräva att spelet startas om.",

	// 25 - Thai
  u8"ภาษาออเวอร์เลย์เปลี่ยนทันที ภาษาของเกมกำหนดผ่าน language ใน configs.user.ini และอาจต้องรีสตาร์ทเกม",

	// 26 - Turkish
  u8"Kaplama dili hemen değişir. Oyun dili configs.user.ini içindeki language ile ayarlanır ve oyunun yeniden başlatılmasını gerektirebilir.",

	// 27 - Ukrainian
  u8"Мова оверлею змінюється одразу. Мова гри задається параметром language у configs.user.ini і може потребувати перезапуску гри.",

	// 28 - Vietnamese
  u8"Ngôn ngữ lớp phủ thay đổi ngay lập tức. Ngôn ngữ trò chơi được đặt bằng language trong configs.user.ini và có thể cần khởi động lại trò chơi.",

	// 29 - Croatian
  u8"Jezik overlaya mijenja se odmah. Jezik igre postavlja se putem language u configs.user.ini i može zahtijevati ponovno pokretanje igre.",
  
  // 30 - Indonesian
  u8"Bahasa overlay langsung berubah. Bahasa game diatur melalui language di configs.user.ini dan mungkin perlu memulai ulang game.",
  

	// 31 - Malay
  u8"Bahasa overlay berubah serta-merta. Bahasa permainan ditetapkan melalui language dalam configs.user.ini dan mungkin memerlukan permulaan semula permainan.",
};

const char translationSave[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Save",

	// 1 - Arabic
  u8"حفظ",

	// 2 - Bulgarian
  u8"Запазване",

	// 3 - Simplified Chinese
  u8"保存",

	// 4 - Traditional Chinese
  u8"儲存",

	// 5 - Czech
  u8"Uložit",

	// 6 - Danish
  u8"Gem",

	// 7 - Dutch
  u8"Opslaan",

	// 8 - Finnish
  u8"Tallenna",

	// 9 - French
  u8"Enregistrer",

	// 10 - German
  u8"Speichern",

	// 11 - Greek
  u8"Αποθήκευση",

	// 12 - Hungarian
  u8"Mentés",

	// 13 - Italian
  u8"Salva",

	// 14 - Japanese
  u8"保存",

	// 15 - Korean
  u8"저장",

	// 16 - Norwegian
  u8"Lagre",

	// 17 - Polish
  u8"Zapisz",

	// 18 - Portuguese
  u8"Guardar",

	// 19 - Brazilian Portuguese
  u8"Salvar",

	// 20 - Romanian
  u8"Salvează",

	// 21 - Russian
  u8"Сохранить",

	// 22 - Spanish
  u8"Guardar",

	// 23 - Latin American
  u8"Guardar",

	// 24 - Swedish
  u8"Spara",

	// 25 - Thai
  u8"บันทึก",

	// 26 - Turkish
  u8"Kaydet",

	// 27 - Ukrainian
  u8"Зберегти",

	// 28 - Vietnamese
  u8"Lưu",

	// 29 - Croatian
  u8"Spremi",
  
  // 30 - Indonesian
  u8"Simpan",
  

	// 31 - Malay
  u8"Simpan",
};

const char translationWarning[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"WARNING",

	// 1 - Arabic
  u8"تحذير",

	// 2 - Bulgarian
  u8"ПРЕДУПРЕЖДЕНИЕ",

	// 3 - Simplified Chinese
  u8"警告",

	// 4 - Traditional Chinese
  u8"警告",

	// 5 - Czech
  u8"VAROVÁNÍ",

	// 6 - Danish
  u8"ADVARSEL",

	// 7 - Dutch
  u8"WAARSCHUWING",

	// 8 - Finnish
  u8"VAROITUS",

	// 9 - French
  u8"AVERTISSEMENT",

	// 10 - German
  u8"WARNUNG",

	// 11 - Greek
  u8"ΠΡΟΕΙΔΟΠΟΙΗΣΗ",

	// 12 - Hungarian
  u8"FIGYELMEZTETÉS",

	// 13 - Italian
  u8"AVVISO",

	// 14 - Japanese
  u8"警告",

	// 15 - Korean
  u8"경고",

	// 16 - Norwegian
  u8"ADVARSEL",

	// 17 - Polish
  u8"OSTRZEŻENIE",

	// 18 - Portuguese
  u8"AVISO",

	// 19 - Brazilian Portuguese
  u8"AVISO",

	// 20 - Romanian
  u8"AVERTISMENT",

	// 21 - Russian
  u8"ВНИМАНИЕ",

	// 22 - Spanish
  u8"ADVERTENCIA",

	// 23 - Latin American
  u8"ADVERTENCIA",

	// 24 - Swedish
  u8"VARNING",

	// 25 - Thai
  u8"คำเตือน",

	// 26 - Turkish
  u8"UYARI",

	// 27 - Ukrainian
  u8"ПОПЕРЕДЖЕННЯ",

	// 28 - Vietnamese
  u8"CẢNH BÁO",

	// 29 - Croatian
  u8"UPOZORENJE",
  
  // 30 - Indonesian
  u8"PERINGATAN",
  

	// 31 - Malay
  u8"AMARAN",
};

const char translationWarningDescription_badAppid[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"AppID is 0, please create a steam_appid.txt with the right appid and restart the game.",

	// 1 - Arabic
  u8"قيمة AppID هي 0. أنشئ ملف steam_appid.txt يحتوي على AppID الصحيح ثم أعد تشغيل اللعبة.",

	// 2 - Bulgarian
  u8"AppID е 0. Създайте файл steam_appid.txt с правилния AppID и рестартирайте играта.",

	// 3 - Simplified Chinese
  u8"AppID 为 0 ，请创建一个具有正确 AppID 的 steam_appid.txt 文件然后重启游戏。",

	// 4 - Traditional Chinese
  u8"AppID 為 0 ，請建立一個具有正確 AppID 的 steam_appid.txt 檔案然後重啟遊戲。",

	// 5 - Czech
  u8"AppID je 0. Vytvoř steam_appid.txt se správným AppID a restartuj hru.",

	// 6 - Danish
  u8"AppID er 0. Opret en steam_appid.txt med det rigtige AppID og genstart spillet.",

	// 7 - Dutch
  u8"AppID is 0. Maak een steam_appid.txt met het juiste AppID en start het spel opnieuw.",

	// 8 - Finnish
  u8"AppID on 0. Luo steam_appid.txt oikealla AppID:llä ja käynnistä peli uudelleen.",

	// 9 - French
  u8"AppID est 0, veuillez créer steam_appid.txt contenant le bon AppID et redémarrer le jeu.",

	// 10 - German
  u8"AppID ist 0. Erstelle eine steam_appid.txt mit der richtigen AppID und starte das Spiel neu.",

	// 11 - Greek
  u8"Το AppID είναι 0. Δημιουργήστε ένα αρχείο steam_appid.txt με το σωστό AppID και επανεκκινήστε το παιχνίδι.",

	// 12 - Hungarian
  u8"Az AppID 0. Hozz létre egy steam_appid.txt fájlt a megfelelő AppID-val, majd indítsd újra a játékot.",

	// 13 - Italian
  u8"AppID è 0, crea un file steam_appid.txt con l’AppID corretto e riavvia il gioco.",

	// 14 - Japanese
  u8"AppIDが0です。正しいAppIDを含むsteam_appid.txtファイルを作成し、ゲームを再起動してください。",

	// 15 - Korean
  u8"AppID가 0입니다. 올바른 AppID가 포함된 steam_appid.txt 파일을 만들고 게임을 다시 시작하세요.",

	// 16 - Norwegian
  u8"AppID er 0. Opprett en steam_appid.txt med riktig AppID og start spillet på nytt.",

	// 17 - Polish
  u8"AppID wynosi 0. Utwórz steam_appid.txt z poprawnym AppID i uruchom grę ponownie.",

	// 18 - Portuguese
  u8"AppID é 0, crie um steam_appid.txt com o AppID correto e reinicie o jogo.",

	// 19 - Brazilian Portuguese
  u8"AppID é 0, crie um steam_appid.txt com o AppID correto e reinicie o jogo.",

	// 20 - Romanian
  u8"AppID este 0. Creează un fișier steam_appid.txt cu AppID-ul corect și repornește jocul.",

	// 21 - Russian
  u8"AppID равен 0, пожалуйста, создайте файл steam_appid.txt с правильным appid и перезапустите игру.",

	// 22 - Spanish
  u8"AppID es 0, crea un steam_appid.txt con el AppID correcto y reinicia el juego.",

	// 23 - Latin American
  u8"AppID es 0, crea un steam_appid.txt con el AppID correcto y reinicia el juego.",

	// 24 - Swedish
  u8"AppID är 0. Skapa en steam_appid.txt med rätt AppID och starta om spelet.",

	// 25 - Thai
  u8"AppID เป็น 0 สร้างไฟล์ steam_appid.txt ที่มี AppID ที่ถูกต้องแล้วรีสตาร์ทเกม",

	// 26 - Turkish
  u8"AppID 0, lütfen doğru appid ile bir steam_appid.txt oluşturun ve oyunu yeniden başlatın.",

	// 27 - Ukrainian
  u8"AppID дорівнює 0. Створіть файл steam_appid.txt із правильним AppID і перезапустіть гру.",

	// 28 - Vietnamese
  u8"AppID là 0. Hãy tạo tệp steam_appid.txt với AppID chính xác và khởi động lại trò chơi.",

	// 29 - Croatian
  u8"AppID je 0. Stvorite steam_appid.txt s ispravnim AppID-om i ponovno pokrenite igru.",
  
  // 30 - Indonesian
  u8"AppID adalah 0. Buat file steam_appid.txt dengan AppID yang benar dan mulai ulang game.",
  

	// 31 - Malay
  u8"AppID ialah 0, sila cipta steam_appid.txt dengan appid yang betul dan mulakan semula permainan.",
};

const char translationWarningDescription_localSave[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"local_save_path detected, the emu is saving locally to the game folder. Please delete it if you don't want this.",

	// 1 - Arabic
  u8"تم اكتشاف local_save_path: يحفظ المحاكي محليًا في مجلد اللعبة. احذفه إذا لم تكن تريد ذلك.",

	// 2 - Bulgarian
  u8"Открит е local_save_path: емулаторът запазва локално в папката на играта. Изтрийте го, ако не желаете това.",

	// 3 - Simplified Chinese
  u8"检测到 local_save_path ，模拟器数据将保存到本地游戏文件夹。如果不想要此行为请删除该文件。",

	// 4 - Traditional Chinese
  u8"檢測到 local_save_path ，模擬器資料將儲存到本地遊戲資料夾。如果不想要此行為請刪除該檔案。",

	// 5 - Czech
  u8"Zjistěn local_save_path: emulátor ukládá lokálně do složky hry. Smaž ho, pokud to nechceš.",

	// 6 - Danish
  u8"local_save_path fundet: emulatoren gemmer lokalt i spilmappen. Slet den, hvis du ikke ønsker dette.",

	// 7 - Dutch
  u8"local_save_path gedetecteerd: de emulator slaat lokaal op in de game-map. Verwijder het als je dit niet wilt.",

	// 8 - Finnish
  u8"local_save_path havaittu: emulaattori tallentaa paikallisesti pelikansioon. Poista se, jos et halua tätä.",

	// 9 - French
  u8"local_save_path détecté, l’émulateur enregistre localement dans le dossier du jeu. Veuillez le supprimer si vous ne le souhaitez pas.",

	// 10 - German
  u8"local_save_path erkannt: Der Emulator speichert lokal im Spielordner. Lösche es, wenn du das nicht möchtest.",

	// 11 - Greek
  u8"Εντοπίστηκε local_save_path: ο εξομοιωτής αποθηκεύει τοπικά στον φάκελο του παιχνιδιού. Διαγράψτε το αν δεν το θέλετε.",

	// 12 - Hungarian
  u8"local_save_path észlelve: az emulátor helyben, a játék mappájában ment. Töröld, ha nem szeretnéd.",

	// 13 - Italian
  u8"local_save_path rilevato: l’emulatore salva localmente nella cartella del gioco. Eliminalo se non lo desideri.",

	// 14 - Japanese
  u8"local_save_pathが検出されました。エミュレーターはゲームフォルダーにローカル保存します。不要な場合は削除してください。",

	// 15 - Korean
  u8"local_save_path가 감지되었습니다. 에뮬레이터가 게임 폴더에 로컬로 저장합니다. 원하지 않으면 삭제하세요.",

	// 16 - Norwegian
  u8"local_save_path oppdaget: emulatoren lagrer lokalt i spillmappen. Slett den hvis du ikke vil ha dette.",

	// 17 - Polish
  u8"Wykryto local_save_path: emulator zapisuje lokalnie w folderze gry. Usuń go, jeśli tego nie chcesz.",

	// 18 - Portuguese
  u8"local_save_path detectado, o emulador está guardadando localmente na pasta do jogo. Elimine-o se não quiser isso.",

	// 19 - Brazilian Portuguese
  u8"local_save_path detectado, o emulador está salvando localmente na pasta do jogo. Exclua-o se não quiser isso.",

	// 20 - Romanian
  u8"S-a detectat local_save_path: emulatorul salvează local în folderul jocului. Șterge-l dacă nu dorești asta.",

	// 21 - Russian
  u8"Обнаружен файл local_save_path, эмулятор сохраняет локально в папку с игрой, если вам это не нужно, удалите его.",

	// 22 - Spanish
  u8"Se detectó local_save_path, el emulador guarda localmente en la carpeta del juego. Elimínalo si no quieres esto.",

	// 23 - Latin American
  u8"Se detectó local_save_path, el emulador guarda localmente en la carpeta del juego. Elimínalo si no quieres esto.",

	// 24 - Swedish
  u8"local_save_path hittades: emulatorn sparar lokalt i spelmappen. Ta bort den om du inte vill ha detta.",

	// 25 - Thai
  u8"ตรวจพบ local_save_path: อีมูเลเตอร์บันทึกไว้ในโฟลเดอร์เกม ลบออกหากไม่ต้องการ",

	// 26 - Turkish
  u8"local_save_path tespit edildi, öykünücü yerel olarak oyun klasörüne kaydediyor. Eğer bunu istemiyorsanız lütfen silin.",

	// 27 - Ukrainian
  u8"Виявлено local_save_path: емулятор зберігає локально в папці гри. Видаліть його, якщо це не потрібно.",

	// 28 - Vietnamese
  u8"Đã phát hiện local_save_path: trình giả lập lưu cục bộ trong thư mục trò chơi. Xóa nếu bạn không muốn điều này.",

	// 29 - Croatian
  u8"Otkriven local_save_path: emulator sprema lokalno u mapu igre. Izbrišite ga ako to ne želite.",
  
  // 30 - Indonesian
  u8"local_save_path terdeteksi: emulator menyimpan secara lokal di folder game. Hapus jika Anda tidak menginginkannya.",
  

	// 31 - Malay
  u8"local_save_path dikesan, emulator menyimpan secara setempat dalam folder permainan. Sila padamkannya jika anda tidak mahu ini.",
};

const char translationSteamOverlayURL[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"The game tried to get the steam overlay to open this url:",

	// 1 - Arabic
  u8"حاولت اللعبة فتح عنوان URL هذا في تراكب Steam:",

	// 2 - Bulgarian
  u8"Играта се опита да отвори този URL в Steam overlay:",

	// 3 - Simplified Chinese
  u8"此游戏尝试使用Steam社区界面打开这个链接：",

	// 4 - Traditional Chinese
  u8"此遊戲嘗試使用Steam社群內嵌介面開啟這個連結：",

	// 5 - Czech
  u8"Hra se pokusila otevřít tuto URL v překryvu Steam:",

	// 6 - Danish
  u8"Spillet forsøgte at åbne denne URL i Steam-overlayet:",

	// 7 - Dutch
  u8"De game probeerde deze URL in de Steam-overlay te openen:",

	// 8 - Finnish
  u8"Peli yritti avata tämän URL-osoitteen Steam-peittoliittymässä:",

	// 9 - French
  u8"Le jeu a voulu ouvrir cette URL par l’overlay Steam :",

	// 10 - German
  u8"Das Spiel wollte diese URL im Steam-Overlay öffnen:",

	// 11 - Greek
  u8"Το παιχνίδι προσπάθησε να ανοίξει αυτό το URL στο Steam overlay:",

	// 12 - Hungarian
  u8"A játék megpróbálta ezt az URL-t a Steam overlayben megnyitni:",

	// 13 - Italian
  u8"Il gioco ha tentato di aprire questo URL nell’overlay Steam:",

	// 14 - Japanese
  u8"ゲームがSteamオーバーレイでこのURLを開こうとしました:",

	// 15 - Korean
  u8"게임이 Steam 오버레이에서 이 URL을 열려고 했습니다:",

	// 16 - Norwegian
  u8"Spillet forsøkte å åpne denne URL-en i Steam-overlegget:",

	// 17 - Polish
  u8"Gra próbowała otworzyć ten adres URL w nakładce Steam:",

	// 18 - Portuguese
  u8"O jogo tentou abrir esta URL com a sobreposição da Steam:",

	// 19 - Brazilian Portuguese
  u8"O jogo tentou abrir esta URL com a sobreposição da Steam:",

	// 20 - Romanian
  u8"Jocul a încercat să deschidă acest URL în overlay-ul Steam:",

	// 21 - Russian
  u8"Игра пыталась заставить оверлей Steam открыть этот url:",

	// 22 - Spanish
  u8"El juego intentó abrir esta URL con la superposición de Steam:",

	// 23 - Latin American
  u8"El juego intentó abrir esta URL con la superposición de Steam:",

	// 24 - Swedish
  u8"Spelet försökte öppna denna URL i Steam-overlayen:",

	// 25 - Thai
  u8"เกมพยายามเปิด URL นี้ใน Steam overlay:",

	// 26 - Turkish
  u8"Oyun, bu URL'yi açmak için Steam arayüzünü açmaya çalıştı:",

	// 27 - Ukrainian
  u8"Гра спробувала відкрити цю URL-адресу в накладці Steam:",

	// 28 - Vietnamese
  u8"Trò chơi đã cố mở URL này trong Steam overlay:",

	// 29 - Croatian
  u8"Igra je pokušala otvoriti ovaj URL u Steam overlayu:",
  
  // 30 - Indonesian
  u8"Game mencoba membuka URL ini di Steam overlay:",
  

	// 31 - Malay
  u8"Permainan cuba membuka url ini dengan overlay Steam:",
};

// C:\Program Files (x86)\Steam\resource\vgui_*.txt
// vgui_close
const char translationClose[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Close",

	// 1 - Arabic
  u8"إغلاق",

	// 2 - Bulgarian
  u8"Затваряне",

	// 3 - Simplified Chinese
  u8"关闭",

	// 4 - Traditional Chinese
  u8"關閉",

	// 5 - Czech
  u8"Zavřít",

	// 6 - Danish
  u8"Luk",

	// 7 - Dutch
  u8"Sluiten",

	// 8 - Finnish
  u8"Sulje",

	// 9 - French
  u8"Fermer",

	// 10 - German
  u8"Schließen",

	// 11 - Greek
  u8"Κλείσιμο",

	// 12 - Hungarian
  u8"Bezárás",

	// 13 - Italian
  u8"Chiudi",

	// 14 - Japanese
  u8"閉じる",

	// 15 - Korean
  u8"닫기",

	// 16 - Norwegian
  u8"Lukk",

	// 17 - Polish
  u8"Zamknij",

	// 18 - Portuguese
  u8"Fechar",

	// 19 - Brazilian Portuguese
  u8"Fechar",

	// 20 - Romanian
  u8"Închide",

	// 21 - Russian
  u8"Закрыть",

	// 22 - Spanish
  u8"Cerrar",

	// 23 - Latin American
  u8"Cerrar",

	// 24 - Swedish
  u8"Stäng",

	// 25 - Thai
  u8"ปิด",

	// 26 - Turkish
  u8"Kapat",

	// 27 - Ukrainian
  u8"Закрити",

	// 28 - Vietnamese
  u8"Đóng",

	// 29 - Croatian
  u8"Zatvori",
  
  // 30 - Indonesian
  u8"Tutup",
  

	// 31 - Malay
  u8"Tutup",
};

const char translationPlaying[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"playing",

	// 1 - Arabic
  u8"يلعب",

	// 2 - Bulgarian
  u8"играе",

	// 3 - Simplified Chinese
  u8"正在玩",

	// 4 - Traditional Chinese
  u8"正在玩",

	// 5 - Czech
  u8"hraje",

	// 6 - Danish
  u8"spiller",

	// 7 - Dutch
  u8"speelt",

	// 8 - Finnish
  u8"pelaa",

	// 9 - French
  u8"joue à",

	// 10 - German
  u8"spielt",

	// 11 - Greek
  u8"παίζει",

	// 12 - Hungarian
  u8"játszik",

	// 13 - Italian
  u8"sta giocando",

	// 14 - Japanese
  u8"プレイ中",

	// 15 - Korean
  u8"플레이 중",

	// 16 - Norwegian
  u8"spiller",

	// 17 - Polish
  u8"gra",

	// 18 - Portuguese
  u8"jogando",

	// 19 - Brazilian Portuguese
  u8"jogando",

	// 20 - Romanian
  u8"joacă",

	// 21 - Russian
  u8"играет в",

	// 22 - Spanish
  u8"jugando",

	// 23 - Latin American
  u8"jugando",

	// 24 - Swedish
  u8"spelar",

	// 25 - Thai
  u8"กำลังเล่น",

	// 26 - Turkish
  u8"oynuyor",

	// 27 - Ukrainian
  u8"грає",

	// 28 - Vietnamese
  u8"đang chơi",

	// 29 - Croatian
  u8"igra",
  
  // 30 - Indonesian
  u8"bermain",
  

	// 31 - Malay
  u8"sedang bermain",
};

const char translationScreenshotSaved[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Screenshot saved: ",

	// 1 - Arabic
  u8"تم حفظ اللقطة: ",

	// 2 - Bulgarian
  u8"Снимката е запазена: ",

	// 3 - Simplified Chinese
  u8"已保存截图：",

	// 4 - Traditional Chinese
  u8"已儲存螢幕擷圖：",

	// 5 - Czech
  u8"Snímek uložen: ",

	// 6 - Danish
  u8"Skærmbillede gemt: ",

	// 7 - Dutch
  u8"Screenshot opgeslagen: ",

	// 8 - Finnish
  u8"Kuvakaappaus tallennettu: ",

	// 9 - French
  u8"Capture d'écran enregistrée : ",

	// 10 - German
  u8"Screenshot gespeichert: ",

	// 11 - Greek
  u8"Το στιγμιότυπο αποθηκεύτηκε: ",

	// 12 - Hungarian
  u8"Képernyőkép mentve: ",

	// 13 - Italian
  u8"Screenshot salvato: ",

	// 14 - Japanese
  u8"スクリーンショットを保存しました: ",

	// 15 - Korean
  u8"스크린샷 저장됨: ",

	// 16 - Norwegian
  u8"Skjermbilde lagret: ",

	// 17 - Polish
  u8"Zapisano zrzut ekranu: ",

	// 18 - Portuguese
  u8"Captura guardada: ",

	// 19 - Brazilian Portuguese
  u8"Captura salva: ",

	// 20 - Romanian
  u8"Captură salvată: ",

	// 21 - Russian
  u8"Снимок экрана сохранён: ",

	// 22 - Spanish
  u8"Captura guardada: ",

	// 23 - Latin American
  u8"Captura guardada: ",

	// 24 - Swedish
  u8"Skärmbild sparad: ",

	// 25 - Thai
  u8"บันทึกภาพหน้าจอแล้ว: ",

	// 26 - Turkish
  u8"Ekran görüntüsü kaydedildi: ",

	// 27 - Ukrainian
  u8"Знімок збережено: ",

	// 28 - Vietnamese
  u8"Đã lưu ảnh chụp màn hình: ",

	// 29 - Croatian
  u8"Snimka spremljena: ",
  
  // 30 - Indonesian
  u8"Tangkapan layar disimpan: ",
  

	// 31 - Malay
  u8"Syot layar disimpan: ",
};

const char translationUnpinAll[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Unpin all",

	// 1 - Arabic
  u8"إلغاء تثبيت الكل",

	// 2 - Bulgarian
  u8"Откачване на всички",

	// 3 - Simplified Chinese
  u8"取消所有置顶",

	// 4 - Traditional Chinese
  u8"取消所有釘選",

	// 5 - Czech
  u8"Odpnout vše",

	// 6 - Danish
  u8"Frigør alle",

	// 7 - Dutch
  u8"Alles losmaken",

	// 8 - Finnish
  u8"Irrota kaikki",

	// 9 - French
  u8"Désépingler tout",

	// 10 - German
  u8"Alle lösen",

	// 11 - Greek
  u8"Ξεκαρφίτσωμα όλων",

	// 12 - Hungarian
  u8"Összes rögzítés feloldása",

	// 13 - Italian
  u8"Rimuovi tutti i fissaggi",

	// 14 - Japanese
  u8"すべてのピンを解除",

	// 15 - Korean
  u8"모든 고정 해제",

	// 16 - Norwegian
  u8"Løsne alle",

	// 17 - Polish
  u8"Odpinuj wszystko",

	// 18 - Portuguese
  u8"Desafixar tudo",

	// 19 - Brazilian Portuguese
  u8"Desafixar tudo",

	// 20 - Romanian
  u8"Anulează toate fixările",

	// 21 - Russian
  u8"Открепить всё",

	// 22 - Spanish
  u8"Desanclar todo",

	// 23 - Latin American
  u8"Desanclar todo",

	// 24 - Swedish
  u8"Släpp alla",

	// 25 - Thai
  u8"เลิกปักหมุดทั้งหมด",

	// 26 - Turkish
  u8"Sabitlemeleri Kaldır",

	// 27 - Ukrainian
  u8"Скасувати закріплення всіх",

	// 28 - Vietnamese
  u8"Bỏ ghim tất cả",

	// 29 - Croatian
  u8"Otkvači sve",
  
  // 30 - Indonesian
  u8"Lepas semua pin",
  

	// 31 - Malay
  u8"Lepaskan semua pin",
};

const char translationDeleteSelected[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Delete selected",

	// 1 - Arabic
  u8"حذف المحدد",

	// 2 - Bulgarian
  u8"Изтриване на избраните",

	// 3 - Simplified Chinese
  u8"删除所选项",

	// 4 - Traditional Chinese
  u8"刪除選取的螢幕擷圖",

	// 5 - Czech
  u8"Smazat vybrané",

	// 6 - Danish
  u8"Slet valgte",

	// 7 - Dutch
  u8"Geselecteerde verwijderen",

	// 8 - Finnish
  u8"Poista valitut",

	// 9 - French
  u8"Supprimer la sélection",

	// 10 - German
  u8"Ausgewählte löschen",

	// 11 - Greek
  u8"Διαγραφή επιλεγμένων",

	// 12 - Hungarian
  u8"Kijelöltek törlése",

	// 13 - Italian
  u8"Elimina selezionati",

	// 14 - Japanese
  u8"選択項目を削除",

	// 15 - Korean
  u8"선택 항목 삭제",

	// 16 - Norwegian
  u8"Slett valgte",

	// 17 - Polish
  u8"Usuń zaznaczone",

	// 18 - Portuguese
  u8"Eliminar selecionadas",

	// 19 - Brazilian Portuguese
  u8"Excluir selecionadas",

	// 20 - Romanian
  u8"Șterge selecția",

	// 21 - Russian
  u8"Удалить выбранное",

	// 22 - Spanish
  u8"Eliminar seleccionadas",

	// 23 - Latin American
  u8"Eliminar seleccionadas",

	// 24 - Swedish
  u8"Ta bort valda",

	// 25 - Thai
  u8"ลบรายการที่เลือก",

	// 26 - Turkish
  u8"Seçilenleri Sil",

	// 27 - Ukrainian
  u8"Видалити вибрані",

	// 28 - Vietnamese
  u8"Xóa mục đã chọn",

	// 29 - Croatian
  u8"Izbriši odabrane",
  
  // 30 - Indonesian
  u8"Hapus yang dipilih",
  

	// 31 - Malay
  u8"Padam yang dipilih",
};

const char translationOpenFolder[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Open Folder",

	// 1 - Arabic
  u8"فتح المجلد",

	// 2 - Bulgarian
  u8"Отваряне на папката",

	// 3 - Simplified Chinese
  u8"打开文件夹",

	// 4 - Traditional Chinese
  u8"開啟資料夾",

	// 5 - Czech
  u8"Otevřít složku",

	// 6 - Danish
  u8"Åbn mappe",

	// 7 - Dutch
  u8"Map openen",

	// 8 - Finnish
  u8"Avaa kansio",

	// 9 - French
  u8"Ouvrir le dossier",

	// 10 - German
  u8"Ordner öffnen",

	// 11 - Greek
  u8"Άνοιγμα φακέλου",

	// 12 - Hungarian
  u8"Mappa megnyitása",

	// 13 - Italian
  u8"Apri cartella",

	// 14 - Japanese
  u8"フォルダーを開く",

	// 15 - Korean
  u8"폴더 열기",

	// 16 - Norwegian
  u8"Åpne mappe",

	// 17 - Polish
  u8"Otwórz folder",

	// 18 - Portuguese
  u8"Abrir pasta",

	// 19 - Brazilian Portuguese
  u8"Abrir pasta",

	// 20 - Romanian
  u8"Deschide folderul",

	// 21 - Russian
  u8"Открыть папку",

	// 22 - Spanish
  u8"Abrir carpeta",

	// 23 - Latin American
  u8"Abrir carpeta",

	// 24 - Swedish
  u8"Öppna mapp",

	// 25 - Thai
  u8"เปิดโฟลเดอร์",

	// 26 - Turkish
  u8"Klasörü Aç",

	// 27 - Ukrainian
  u8"Відкрити папку",

	// 28 - Vietnamese
  u8"Mở thư mục",

	// 29 - Croatian
  u8"Otvori mapu",
  
  // 30 - Indonesian
  u8"Buka folder",
  

	// 31 - Malay
  u8"Buka Folder",
};

const char translationNoScreenshotsYet[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"No screenshots yet",

	// 1 - Arabic
  u8"لا توجد لقطات شاشة بعد",

	// 2 - Bulgarian
  u8"Все още няма екранни снимки",

	// 3 - Simplified Chinese
  u8"暂无截图",

	// 4 - Traditional Chinese
  u8"目前尚無螢幕擷圖",

	// 5 - Czech
  u8"Zatím žádné snímky",

	// 6 - Danish
  u8"Ingen skærmbilleder endnu",

	// 7 - Dutch
  u8"Nog geen screenshots",

	// 8 - Finnish
  u8"Ei kuvakaappauksia vielä",

	// 9 - French
  u8"Aucune capture d’écran pour le moment",

	// 10 - German
  u8"Noch keine Screenshots",

	// 11 - Greek
  u8"Δεν υπάρχουν ακόμη στιγμιότυπα",

	// 12 - Hungarian
  u8"Még nincsenek képernyőképek",

	// 13 - Italian
  u8"Ancora nessuno screenshot",

	// 14 - Japanese
  u8"スクリーンショットはまだありません",

	// 15 - Korean
  u8"아직 스크린샷이 없습니다",

	// 16 - Norwegian
  u8"Ingen skjermbilder ennå",

	// 17 - Polish
  u8"Brak zrzutów ekranu",

	// 18 - Portuguese
  u8"Ainda não há capturas",

	// 19 - Brazilian Portuguese
  u8"Ainda não há capturas",

	// 20 - Romanian
  u8"Încă nu există capturi",

	// 21 - Russian
  u8"Снимков экрана пока нет",

	// 22 - Spanish
  u8"Aún no hay capturas",

	// 23 - Latin American
  u8"Aún no hay capturas",

	// 24 - Swedish
  u8"Inga skärmbilder ännu",

	// 25 - Thai
  u8"ยังไม่มีภาพหน้าจอ",

	// 26 - Turkish
  u8"Henüz ekran görüntüsü bulunmuyor",

	// 27 - Ukrainian
  u8"Знімків екрана ще немає",

	// 28 - Vietnamese
  u8"Chưa có ảnh chụp màn hình",

	// 29 - Croatian
  u8"Još nema snimki",
  
  // 30 - Indonesian
  u8"Belum ada tangkapan layar",
  

	// 31 - Malay
  u8"Belum ada syot layar",
};

const char translationDelete[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Delete",

	// 1 - Arabic
  u8"حذف",

	// 2 - Bulgarian
  u8"Изтриване",

	// 3 - Simplified Chinese
  u8"删除",

	// 4 - Traditional Chinese
  u8"刪除",

	// 5 - Czech
  u8"Smazat",

	// 6 - Danish
  u8"Slet",

	// 7 - Dutch
  u8"Verwijderen",

	// 8 - Finnish
  u8"Poista",

	// 9 - French
  u8"Supprimer",

	// 10 - German
  u8"Löschen",

	// 11 - Greek
  u8"Διαγραφή",

	// 12 - Hungarian
  u8"Törlés",

	// 13 - Italian
  u8"Elimina",

	// 14 - Japanese
  u8"削除",

	// 15 - Korean
  u8"삭제",

	// 16 - Norwegian
  u8"Slett",

	// 17 - Polish
  u8"Usuń",

	// 18 - Portuguese
  u8"Eliminar",

	// 19 - Brazilian Portuguese
  u8"Excluir",

	// 20 - Romanian
  u8"Șterge",

	// 21 - Russian
  u8"Удалить",

	// 22 - Spanish
  u8"Eliminar",

	// 23 - Latin American
  u8"Eliminar",

	// 24 - Swedish
  u8"Ta bort",

	// 25 - Thai
  u8"ลบ",

	// 26 - Turkish
  u8"Sil",

	// 27 - Ukrainian
  u8"Видалити",

	// 28 - Vietnamese
  u8"Xóa",

	// 29 - Croatian
  u8"Izbriši",
  
  // 30 - Indonesian
  u8"Hapus",
  

	// 31 - Malay
  u8"Padam",
};

const char translationScreenshotPreview[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Screenshot Preview",

	// 1 - Arabic
  u8"معاينة لقطة الشاشة",

	// 2 - Bulgarian
  u8"Преглед на снимката",

	// 3 - Simplified Chinese
  u8"截图预览",

	// 4 - Traditional Chinese
  u8"預覽螢幕擷圖",

	// 5 - Czech
  u8"Náhled snímku",

	// 6 - Danish
  u8"Forhåndsvisning af skærmbillede",

	// 7 - Dutch
  u8"Screenshotvoorbeeld",

	// 8 - Finnish
  u8"Kuvakaappauksen esikatselu",

	// 9 - French
  u8"Aperçu de la capture d'écran",

	// 10 - German
  u8"Screenshot-Vorschau",

	// 11 - Greek
  u8"Προεπισκόπηση στιγμιότυπου",

	// 12 - Hungarian
  u8"Képernyőkép előnézete",

	// 13 - Italian
  u8"Anteprima screenshot",

	// 14 - Japanese
  u8"スクリーンショットのプレビュー",

	// 15 - Korean
  u8"스크린샷 미리보기",

	// 16 - Norwegian
  u8"Forhåndsvisning av skjermbilde",

	// 17 - Polish
  u8"Podgląd zrzutu ekranu",

	// 18 - Portuguese
  u8"Pré-visualização da captura",

	// 19 - Brazilian Portuguese
  u8"Pré-visualização da captura",

	// 20 - Romanian
  u8"Previzualizare captură",

	// 21 - Russian
  u8"Предпросмотр снимка экрана",

	// 22 - Spanish
  u8"Vista previa de captura",

	// 23 - Latin American
  u8"Vista previa de captura",

	// 24 - Swedish
  u8"Förhandsvisning av skärmbild",

	// 25 - Thai
  u8"ตัวอย่างภาพหน้าจอ",

	// 26 - Turkish
  u8"Ekran Görüntüsü Önizlemesi",

	// 27 - Ukrainian
  u8"Попередній перегляд знімка",

	// 28 - Vietnamese
  u8"Xem trước ảnh chụp màn hình",

	// 29 - Croatian
  u8"Pregled snimke",
  
  // 30 - Indonesian
  u8"Pratinjau tangkapan layar",
  

	// 31 - Malay
  u8"Pratonton Syot Layar",
};

const char translationPrev[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"< Prev",

	// 1 - Arabic
  u8"< السابق",

	// 2 - Bulgarian
  u8"< Предишно",

	// 3 - Simplified Chinese
  u8"< 上一项",

	// 4 - Traditional Chinese
  u8"< 上一張",

	// 5 - Czech
  u8"< Předchozí",

	// 6 - Danish
  u8"< Forrige",

	// 7 - Dutch
  u8"< Vorige",

	// 8 - Finnish
  u8"< Edellinen",

	// 9 - French
  u8"< Préc.",

	// 10 - German
  u8"< Zurück",

	// 11 - Greek
  u8"< Προηγούμενο",

	// 12 - Hungarian
  u8"< Előző",

	// 13 - Italian
  u8"< Precedente",

	// 14 - Japanese
  u8"< 前へ",

	// 15 - Korean
  u8"< 이전",

	// 16 - Norwegian
  u8"< Forrige",

	// 17 - Polish
  u8"< Poprzedni",

	// 18 - Portuguese
  u8"< Anterior",

	// 19 - Brazilian Portuguese
  u8"< Anterior",

	// 20 - Romanian
  u8"< Anterior",

	// 21 - Russian
  u8"< Пред.",

	// 22 - Spanish
  u8"< Anterior",

	// 23 - Latin American
  u8"< Anterior",

	// 24 - Swedish
  u8"< Föregående",

	// 25 - Thai
  u8"< ก่อนหน้า",

	// 26 - Turkish
  u8"< Önceki",

	// 27 - Ukrainian
  u8"< Попередній",

	// 28 - Vietnamese
  u8"< Trước",

	// 29 - Croatian
  u8"< Prethodno",
  
  // 30 - Indonesian
  u8"< Sebelumnya",
  

	// 31 - Malay
  u8"< Sebelum",
};

const char translationPin[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Pin",

	// 1 - Arabic
  u8"تثبيت",

	// 2 - Bulgarian
  u8"Закачване",

	// 3 - Simplified Chinese
  u8"置顶",

	// 4 - Traditional Chinese
  u8"釘選",

	// 5 - Czech
  u8"Připnout",

	// 6 - Danish
  u8"Fastgør",

	// 7 - Dutch
  u8"Vastmaken",

	// 8 - Finnish
  u8"Kiinnitä",

	// 9 - French
  u8"Épingler",

	// 10 - German
  u8"Anheften",

	// 11 - Greek
  u8"Καρφίτσωμα",

	// 12 - Hungarian
  u8"Rögzítés",

	// 13 - Italian
  u8"Fissa",

	// 14 - Japanese
  u8"ピン留め",

	// 15 - Korean
  u8"고정",

	// 16 - Norwegian
  u8"Fest",

	// 17 - Polish
  u8"Przypnij",

	// 18 - Portuguese
  u8"Fixar",

	// 19 - Brazilian Portuguese
  u8"Fixar",

	// 20 - Romanian
  u8"Fixează",

	// 21 - Russian
  u8"Закрепить",

	// 22 - Spanish
  u8"Anclar",

	// 23 - Latin American
  u8"Anclar",

	// 24 - Swedish
  u8"Fäst",

	// 25 - Thai
  u8"ปักหมุด",

	// 26 - Turkish
  u8"Sabitle",

	// 27 - Ukrainian
  u8"Закріпити",

	// 28 - Vietnamese
  u8"Ghim",

	// 29 - Croatian
  u8"Prikvači",
  
  // 30 - Indonesian
  u8"Sematkan",
  

	// 31 - Malay
  u8"Sematkan",
};

const char translationCrop[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Crop",

	// 1 - Arabic
  u8"قص",

	// 2 - Bulgarian
  u8"Изрязване",

	// 3 - Simplified Chinese
  u8"裁剪",

	// 4 - Traditional Chinese
  u8"裁切",

	// 5 - Czech
  u8"Oříznout",

	// 6 - Danish
  u8"Beskær",

	// 7 - Dutch
  u8"Bijsnijden",

	// 8 - Finnish
  u8"Rajaa",

	// 9 - French
  u8"Recadrer",

	// 10 - German
  u8"Zuschneiden",

	// 11 - Greek
  u8"Περικοπή",

	// 12 - Hungarian
  u8"Kivágás",

	// 13 - Italian
  u8"Ritaglia",

	// 14 - Japanese
  u8"切り抜き",

	// 15 - Korean
  u8"자르기",

	// 16 - Norwegian
  u8"Beskjær",

	// 17 - Polish
  u8"Przytnij",

	// 18 - Portuguese
  u8"Recortar",

	// 19 - Brazilian Portuguese
  u8"Recortar",

	// 20 - Romanian
  u8"Decupează",

	// 21 - Russian
  u8"Обрезать",

	// 22 - Spanish
  u8"Recortar",

	// 23 - Latin American
  u8"Recortar",

	// 24 - Swedish
  u8"Beskär",

	// 25 - Thai
  u8"ครอป",

	// 26 - Turkish
  u8"Kırp",

	// 27 - Ukrainian
  u8"Обрізати",

	// 28 - Vietnamese
  u8"Cắt",

	// 29 - Croatian
  u8"Obreži",
  
  // 30 - Indonesian
  u8"Pangkas",
  

	// 31 - Malay
  u8"Potong",
};

const char translationNext[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Next >",

	// 1 - Arabic
  u8"التالي >",

	// 2 - Bulgarian
  u8"Следващо >",

	// 3 - Simplified Chinese
  u8"下一项 >",

	// 4 - Traditional Chinese
  u8"下一張 >",

	// 5 - Czech
  u8"Další >",

	// 6 - Danish
  u8"Næste >",

	// 7 - Dutch
  u8"Volgende >",

	// 8 - Finnish
  u8"Seuraava >",

	// 9 - French
  u8"Suiv. >",

	// 10 - German
  u8"Weiter >",

	// 11 - Greek
  u8"Επόμενο >",

	// 12 - Hungarian
  u8"Következő >",

	// 13 - Italian
  u8"Successivo >",

	// 14 - Japanese
  u8"次へ >",

	// 15 - Korean
  u8"다음 >",

	// 16 - Norwegian
  u8"Neste >",

	// 17 - Polish
  u8"Następny >",

	// 18 - Portuguese
  u8"Próximo >",

	// 19 - Brazilian Portuguese
  u8"Próximo >",

	// 20 - Romanian
  u8"Următor >",

	// 21 - Russian
  u8"След. >",

	// 22 - Spanish
  u8"Siguiente >",

	// 23 - Latin American
  u8"Siguiente >",

	// 24 - Swedish
  u8"Nästa >",

	// 25 - Thai
  u8"ถัดไป >",

	// 26 - Turkish
  u8"Sonraki >",

	// 27 - Ukrainian
  u8"Наступний >",

	// 28 - Vietnamese
  u8"Tiếp >",

	// 29 - Croatian
  u8"Sljedeće >",
  
  // 30 - Indonesian
  u8"Berikutnya >",
  

	// 31 - Malay
  u8"Seterusnya >",
};

const char translationDeleteThisScreenshot[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Delete this screenshot?",

	// 1 - Arabic
  u8"هل تريد حذف لقطة الشاشة هذه؟",

	// 2 - Bulgarian
  u8"Да се изтрие ли тази снимка?",

	// 3 - Simplified Chinese
  u8"是否删除该截图？",

	// 4 - Traditional Chinese
  u8"要刪除這張螢幕擷圖嗎？",

	// 5 - Czech
  u8"Smazat tento snímek?",

	// 6 - Danish
  u8"Slet dette skærmbillede?",

	// 7 - Dutch
  u8"Deze screenshot verwijderen?",

	// 8 - Finnish
  u8"Poistetaanko tämä kuvakaappaus?",

	// 9 - French
  u8"Supprimer cette capture d'écran ?",

	// 10 - German
  u8"Diesen Screenshot löschen?",

	// 11 - Greek
  u8"Διαγραφή αυτού του στιγμιότυπου;",

	// 12 - Hungarian
  u8"Törlöd ezt a képernyőképet?",

	// 13 - Italian
  u8"Eliminare questo screenshot?",

	// 14 - Japanese
  u8"このスクリーンショットを削除しますか？",

	// 15 - Korean
  u8"이 스크린샷을 삭제할까요?",

	// 16 - Norwegian
  u8"Slette dette skjermbildet?",

	// 17 - Polish
  u8"Usunąć ten zrzut ekranu?",

	// 18 - Portuguese
  u8"Eliminar esta captura?",

	// 19 - Brazilian Portuguese
  u8"Excluir esta captura?",

	// 20 - Romanian
  u8"Ștergi această captură?",

	// 21 - Russian
  u8"Удалить этот снимок экрана?",

	// 22 - Spanish
  u8"¿Eliminar esta captura?",

	// 23 - Latin American
  u8"¿Eliminar esta captura?",

	// 24 - Swedish
  u8"Ta bort denna skärmbild?",

	// 25 - Thai
  u8"ลบภาพหน้าจอนี้หรือไม่?",

	// 26 - Turkish
  u8"Bu ekran görüntüsünü silmek istiyor musunuz?",

	// 27 - Ukrainian
  u8"Видалити цей знімок?",

	// 28 - Vietnamese
  u8"Xóa ảnh chụp màn hình này?",

	// 29 - Croatian
  u8"Izbrisati ovu snimku?",
  
  // 30 - Indonesian
  u8"Hapus tangkapan layar ini?",
  

	// 31 - Malay
  u8"Padam syot layar ini?",
};

const char translationDeleteAllScelectedScreenshots[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Delete all selected screenshots?",

	// 1 - Arabic
  u8"هل تريد حذف جميع لقطات الشاشة المحددة؟",

	// 2 - Bulgarian
  u8"Да се изтрият ли всички избрани снимки?",

	// 3 - Simplified Chinese
  u8"是否删除所有截图？",

	// 4 - Traditional Chinese
  u8"要刪除所有已選取的螢幕擷圖嗎？",

	// 5 - Czech
  u8"Smazat všechny vybrané snímky?",

	// 6 - Danish
  u8"Slet alle valgte skærmbilleder?",

	// 7 - Dutch
  u8"Alle geselecteerde screenshots verwijderen?",

	// 8 - Finnish
  u8"Poistetaanko kaikki valitut kuvakaappaukset?",

	// 9 - French
  u8"Supprimer toutes les captures d'écran sélectionnées ?",

	// 10 - German
  u8"Alle ausgewählten Screenshots löschen?",

	// 11 - Greek
  u8"Διαγραφή όλων των επιλεγμένων στιγμιότυπων;",

	// 12 - Hungarian
  u8"Törlöd az összes kijelölt képernyőképet?",

	// 13 - Italian
  u8"Eliminare tutti gli screenshot selezionati?",

	// 14 - Japanese
  u8"選択したすべてのスクリーンショットを削除しますか？",

	// 15 - Korean
  u8"선택한 모든 스크린샷을 삭제할까요?",

	// 16 - Norwegian
  u8"Slette alle valgte skjermbilder?",

	// 17 - Polish
  u8"Usunąć wszystkie zaznaczone zrzuty ekranu?",

	// 18 - Portuguese
  u8"Eliminar todas as capturas selecionadas?",

	// 19 - Brazilian Portuguese
  u8"Excluir todas as capturas selecionadas?",

	// 20 - Romanian
  u8"Ștergi toate capturile selectate?",

	// 21 - Russian
  u8"Удалить все выбранные снимки экрана?",

	// 22 - Spanish
  u8"¿Eliminar todas las capturas seleccionadas?",

	// 23 - Latin American
  u8"¿Eliminar todas las capturas seleccionadas?",

	// 24 - Swedish
  u8"Ta bort alla valda skärmbilder?",

	// 25 - Thai
  u8"ลบภาพหน้าจอที่เลือกทั้งหมดหรือไม่?",

	// 26 - Turkish
  u8"Seçili tüm ekran görüntülerini silmek istiyor musunuz?",

	// 27 - Ukrainian
  u8"Видалити всі вибрані знімки?",

	// 28 - Vietnamese
  u8"Xóa tất cả ảnh chụp màn hình đã chọn?",

	// 29 - Croatian
  u8"Izbrisati sve odabrane snimke?",
  
  // 30 - Indonesian
  u8"Hapus semua tangkapan layar yang dipilih?",
  

	// 31 - Malay
  u8"Padam semua syot layar yang dipilih?",
};

const char translationYes[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Yes",

	// 1 - Arabic
  u8"نعم",

	// 2 - Bulgarian
  u8"Да",

	// 3 - Simplified Chinese
  u8"是",

	// 4 - Traditional Chinese
  u8"是",

	// 5 - Czech
  u8"Ano",

	// 6 - Danish
  u8"Ja",

	// 7 - Dutch
  u8"Ja",

	// 8 - Finnish
  u8"Kyllä",

	// 9 - French
  u8"Oui",

	// 10 - German
  u8"Ja",

	// 11 - Greek
  u8"Ναι",

	// 12 - Hungarian
  u8"Igen",

	// 13 - Italian
  u8"Sì",

	// 14 - Japanese
  u8"はい",

	// 15 - Korean
  u8"예",

	// 16 - Norwegian
  u8"Ja",

	// 17 - Polish
  u8"Tak",

	// 18 - Portuguese
  u8"Sim",

	// 19 - Brazilian Portuguese
  u8"Sim",

	// 20 - Romanian
  u8"Da",

	// 21 - Russian
  u8"Да",

	// 22 - Spanish
  u8"Sí",

	// 23 - Latin American
  u8"Sí",

	// 24 - Swedish
  u8"Ja",

	// 25 - Thai
  u8"ใช่",

	// 26 - Turkish
  u8"Evet",

	// 27 - Ukrainian
  u8"Так",

	// 28 - Vietnamese
  u8"Có",

	// 29 - Croatian
  u8"Da",
  
  // 30 - Indonesian
  u8"Ya",
  

	// 31 - Malay
  u8"Ya",
};

const char translationNo[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"No",

	// 1 - Arabic
  u8"لا",

	// 2 - Bulgarian
  u8"Не",

	// 3 - Simplified Chinese
  u8"否",

	// 4 - Traditional Chinese
  u8"否",

	// 5 - Czech
  u8"Ne",

	// 6 - Danish
  u8"Nej",

	// 7 - Dutch
  u8"Nee",

	// 8 - Finnish
  u8"Ei",

	// 9 - French
  u8"Non",

	// 10 - German
  u8"Nein",

	// 11 - Greek
  u8"Όχι",

	// 12 - Hungarian
  u8"Nem",

	// 13 - Italian
  u8"No",

	// 14 - Japanese
  u8"いいえ",

	// 15 - Korean
  u8"아니요",

	// 16 - Norwegian
  u8"Nei",

	// 17 - Polish
  u8"Nie",

	// 18 - Portuguese
  u8"Não",

	// 19 - Brazilian Portuguese
  u8"Não",

	// 20 - Romanian
  u8"Nu",

	// 21 - Russian
  u8"Нет",

	// 22 - Spanish
  u8"No",

	// 23 - Latin American
  u8"No",

	// 24 - Swedish
  u8"Nej",

	// 25 - Thai
  u8"ไม่",

	// 26 - Turkish
  u8"Hayır",

	// 27 - Ukrainian
  u8"Ні",

	// 28 - Vietnamese
  u8"Không",

	// 29 - Croatian
  u8"Ne",
  
  // 30 - Indonesian
  u8"Tidak",
  

	// 31 - Malay
  u8"Tidak",
};

const char translationConfirmDelete[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Confirm Delete",

	// 1 - Arabic
  u8"تأكيد الحذف",

	// 2 - Bulgarian
  u8"Потвърждаване на изтриването",

	// 3 - Simplified Chinese
  u8"确认删除",

	// 4 - Traditional Chinese
  u8"確認刪除",

	// 5 - Czech
  u8"Potvrdit smazání",

	// 6 - Danish
  u8"Bekræft sletning",

	// 7 - Dutch
  u8"Verwijderen bevestigen",

	// 8 - Finnish
  u8"Vahvista poisto",

	// 9 - French
  u8"Confirmer la suppression",

	// 10 - German
  u8"Löschen bestätigen",

	// 11 - Greek
  u8"Επιβεβαίωση διαγραφής",

	// 12 - Hungarian
  u8"Törlés megerősítése",

	// 13 - Italian
  u8"Conferma eliminazione",

	// 14 - Japanese
  u8"削除を確認",

	// 15 - Korean
  u8"삭제 확인",

	// 16 - Norwegian
  u8"Bekreft sletting",

	// 17 - Polish
  u8"Potwierdź usunięcie",

	// 18 - Portuguese
  u8"Confirmar exclusão",

	// 19 - Brazilian Portuguese
  u8"Confirmar exclusão",

	// 20 - Romanian
  u8"Confirmă ștergerea",

	// 21 - Russian
  u8"Подтвердить удаление",

	// 22 - Spanish
  u8"Confirmar eliminación",

	// 23 - Latin American
  u8"Confirmar eliminación",

	// 24 - Swedish
  u8"Bekräfta borttagning",

	// 25 - Thai
  u8"ยืนยันการลบ",

	// 26 - Turkish
  u8"Silme İşlemini Onayla",

	// 27 - Ukrainian
  u8"Підтвердити видалення",

	// 28 - Vietnamese
  u8"Xác nhận xóa",

	// 29 - Croatian
  u8"Potvrdi brisanje",
  
  // 30 - Indonesian
  u8"Konfirmasi hapus",
  

	// 31 - Malay
  u8"Sahkan Padam",
};

const char translationConfirm[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Confirm",

	// 1 - Arabic
  u8"تأكيد",

	// 2 - Bulgarian
  u8"Потвърждаване",

	// 3 - Simplified Chinese
  u8"确认",

	// 4 - Traditional Chinese
  u8"確認",

	// 5 - Czech
  u8"Potvrdit",

	// 6 - Danish
  u8"Bekræft",

	// 7 - Dutch
  u8"Bevestigen",

	// 8 - Finnish
  u8"Vahvista",

	// 9 - French
  u8"Confirmer",

	// 10 - German
  u8"Bestätigen",

	// 11 - Greek
  u8"Επιβεβαίωση",

	// 12 - Hungarian
  u8"Megerősítés",

	// 13 - Italian
  u8"Conferma",

	// 14 - Japanese
  u8"確認",

	// 15 - Korean
  u8"확인",

	// 16 - Norwegian
  u8"Bekreft",

	// 17 - Polish
  u8"Potwierdź",

	// 18 - Portuguese
  u8"Confirmar",

	// 19 - Brazilian Portuguese
  u8"Confirmar",

	// 20 - Romanian
  u8"Confirmă",

	// 21 - Russian
  u8"Подтвердить",

	// 22 - Spanish
  u8"Confirmar",

	// 23 - Latin American
  u8"Confirmar",

	// 24 - Swedish
  u8"Bekräfta",

	// 25 - Thai
  u8"ยืนยัน",

	// 26 - Turkish
  u8"Onayla",

	// 27 - Ukrainian
  u8"Підтвердити",

	// 28 - Vietnamese
  u8"Xác nhận",

	// 29 - Croatian
  u8"Potvrdi",
  
  // 30 - Indonesian
  u8"Konfirmasi",
  

	// 31 - Malay
  u8"Sahkan",
};

const char translationCancel[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Cancel",

	// 1 - Arabic
  u8"إلغاء",

	// 2 - Bulgarian
  u8"Отказ",

	// 3 - Simplified Chinese
  u8"取消",

	// 4 - Traditional Chinese
  u8"取消",

	// 5 - Czech
  u8"Zrušit",

	// 6 - Danish
  u8"Annuller",

	// 7 - Dutch
  u8"Annuleren",

	// 8 - Finnish
  u8"Peruuta",

	// 9 - French
  u8"Annuler",

	// 10 - German
  u8"Abbrechen",

	// 11 - Greek
  u8"Ακύρωση",

	// 12 - Hungarian
  u8"Mégse",

	// 13 - Italian
  u8"Annulla",

	// 14 - Japanese
  u8"キャンセル",

	// 15 - Korean
  u8"취소",

	// 16 - Norwegian
  u8"Avbryt",

	// 17 - Polish
  u8"Anuluj",

	// 18 - Portuguese
  u8"Cancelar",

	// 19 - Brazilian Portuguese
  u8"Cancelar",

	// 20 - Romanian
  u8"Anulează",

	// 21 - Russian
  u8"Отмена",

	// 22 - Spanish
  u8"Cancelar",

	// 23 - Latin American
  u8"Cancelar",

	// 24 - Swedish
  u8"Avbryt",

	// 25 - Thai
  u8"ยกเลิก",

	// 26 - Turkish
  u8"İptal Et",

	// 27 - Ukrainian
  u8"Скасувати",

	// 28 - Vietnamese
  u8"Hủy",

	// 29 - Croatian
  u8"Odustani",
  
  // 30 - Indonesian
  u8"Batal",
  

	// 31 - Malay
  u8"Batalkan",
};

const char translationPinnedScreenshots[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Pinned Screenshot###pinned_ss_%llu",

	// 1 - Arabic
  u8"لقطة شاشة مثبتة###pinned_ss_%llu",

	// 2 - Bulgarian
  u8"Закачена снимка###pinned_ss_%llu",

	// 3 - Simplified Chinese
  u8"置顶截图###pinned_ss_%llu",

	// 4 - Traditional Chinese
  u8"已釘選的螢幕擷圖###pinned_ss_%llu",

	// 5 - Czech
  u8"Připnutý snímek###pinned_ss_%llu",

	// 6 - Danish
  u8"Fastgjort skærmbillede###pinned_ss_%llu",

	// 7 - Dutch
  u8"Vastgemaakte screenshot###pinned_ss_%llu",

	// 8 - Finnish
  u8"Kiinnitetty kuvakaappaus###pinned_ss_%llu",

	// 9 - French
  u8"Capture d'écran épinglée###pinned_ss_%llu",

	// 10 - German
  u8"Angehefteter Screenshot###pinned_ss_%llu",

	// 11 - Greek
  u8"Καρφιτσωμένο στιγμιότυπο###pinned_ss_%llu",

	// 12 - Hungarian
  u8"Rögzített képernyőkép###pinned_ss_%llu",

	// 13 - Italian
  u8"Screenshot fissato###pinned_ss_%llu",

	// 14 - Japanese
  u8"ピン留めしたスクリーンショット###pinned_ss_%llu",

	// 15 - Korean
  u8"고정된 스크린샷###pinned_ss_%llu",

	// 16 - Norwegian
  u8"Festet skjermbilde###pinned_ss_%llu",

	// 17 - Polish
  u8"Przypięty zrzut ekranu###pinned_ss_%llu",

	// 18 - Portuguese
  u8"Captura fixada###pinned_ss_%llu",

	// 19 - Brazilian Portuguese
  u8"Captura fixada###pinned_ss_%llu",

	// 20 - Romanian
  u8"Captură fixată###pinned_ss_%llu",

	// 21 - Russian
  u8"Закреплённый снимок экрана###pinned_ss_%llu",

	// 22 - Spanish
  u8"Captura fijada###pinned_ss_%llu",

	// 23 - Latin American
  u8"Captura fijada###pinned_ss_%llu",

	// 24 - Swedish
  u8"Fäst skärmbild###pinned_ss_%llu",

	// 25 - Thai
  u8"ภาพหน้าจอที่ปักหมุด###pinned_ss_%llu",

	// 26 - Turkish
  u8"Sabitlenmiş Ekran Görüntüsü###pinned_ss_%llu",

	// 27 - Ukrainian
  u8"Закріплений знімок###pinned_ss_%llu",

	// 28 - Vietnamese
  u8"Ảnh chụp màn hình đã ghim###pinned_ss_%llu",

	// 29 - Croatian
  u8"Prikvačena snimka###pinned_ss_%llu",
  
  // 30 - Indonesian
  u8"Tangkapan layar disematkan###pinned_ss_%llu",
  

	// 31 - Malay
  u8"Syot Layar Disematkan###pinned_ss_%llu",
};

const char translationOpacity[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Opacity",

	// 1 - Arabic
  u8"الشفافية",

	// 2 - Bulgarian
  u8"Непрозрачност",

	// 3 - Simplified Chinese
  u8"透明度",

	// 4 - Traditional Chinese
  u8"不透明度",

	// 5 - Czech
  u8"Neprůhlednost",

	// 6 - Danish
  u8"Gennemsigtighed",

	// 7 - Dutch
  u8"Dekking",

	// 8 - Finnish
  u8"Peittävyys",

	// 9 - French
  u8"Opacité",

	// 10 - German
  u8"Deckkraft",

	// 11 - Greek
  u8"Αδιαφάνεια",

	// 12 - Hungarian
  u8"Átlátszatlanság",

	// 13 - Italian
  u8"Opacità",

	// 14 - Japanese
  u8"不透明度",

	// 15 - Korean
  u8"불투명도",

	// 16 - Norwegian
  u8"Ugjennomsiktighet",

	// 17 - Polish
  u8"Nieprzezroczystość",

	// 18 - Portuguese
  u8"Opacidade",

	// 19 - Brazilian Portuguese
  u8"Opacidade",

	// 20 - Romanian
  u8"Opacitate",

	// 21 - Russian
  u8"Прозрачность",

	// 22 - Spanish
  u8"Opacidad",

	// 23 - Latin American
  u8"Opacidad",

	// 24 - Swedish
  u8"Opacitet",

	// 25 - Thai
  u8"ความทึบ",

	// 26 - Turkish
  u8"Opaklık",

	// 27 - Ukrainian
  u8"Непрозорість",

	// 28 - Vietnamese
  u8"Độ mờ đục",

	// 29 - Croatian
  u8"Neprozirnost",
  
  // 30 - Indonesian
  u8"Opasitas",
  

	// 31 - Malay
  u8"Kelegapan",
};

const char translationAutoAcceptFriendInvite[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Invitations are controlled by auto_accept_invite.txt!",

	// 1 - Arabic
  u8"تتحكم auto_accept_invite.txt في الدعوات!",

	// 2 - Bulgarian
  u8"Поканите се контролират от auto_accept_invite.txt!",

	// 3 - Simplified Chinese
  u8"邀请正由 auto_accept_invite.txt 控制！",

	// 4 - Traditional Chinese
  u8"邀請正由 auto_accept_invite.txt 控制！",

	// 5 - Czech
  u8"Pozvánky se řídí souborem auto_accept_invite.txt!",

	// 6 - Danish
  u8"Invitationer styres af auto_accept_invite.txt!",

	// 7 - Dutch
  u8"Uitnodigingen worden beheerd door auto_accept_invite.txt!",

	// 8 - Finnish
  u8"Kutsuja hallitsee auto_accept_invite.txt!",

	// 9 - French
  u8"Les invitations sont gérées par auto_accept_invite.txt !",

	// 10 - German
  u8"Einladungen werden durch auto_accept_invite.txt gesteuert!",

	// 11 - Greek
  u8"Οι προσκλήσεις ελέγχονται από το auto_accept_invite.txt!",

	// 12 - Hungarian
  u8"A meghívókat az auto_accept_invite.txt szabályozza!",

	// 13 - Italian
  u8"Gli inviti sono controllati da auto_accept_invite.txt!",

	// 14 - Japanese
  u8"招待はauto_accept_invite.txtで制御されます！",

	// 15 - Korean
  u8"초대 여부는 auto_accept_invite.txt로 제어됩니다!",

	// 16 - Norwegian
  u8"Invitasjoner kontrolleres av auto_accept_invite.txt!",

	// 17 - Polish
  u8"Zaproszenia są kontrolowane przez auto_accept_invite.txt!",

	// 18 - Portuguese
  u8"Os convites são controlados por auto_accept_invite.txt!",

	// 19 - Brazilian Portuguese
  u8"Os convites são controlados por auto_accept_invite.txt!",

	// 20 - Romanian
  u8"Invitațiile sunt controlate de auto_accept_invite.txt!",

	// 21 - Russian
  u8"Приглашения управляются файлом auto_accept_invite.txt!",

	// 22 - Spanish
  u8"¡Las invitaciones se controlan mediante auto_accept_invite.txt!",

	// 23 - Latin American
  u8"¡Las invitaciones se controlan mediante auto_accept_invite.txt!",

	// 24 - Swedish
  u8"Inbjudningar styrs av auto_accept_invite.txt!",

	// 25 - Thai
  u8"คำเชิญถูกควบคุมโดย auto_accept_invite.txt!",

	// 26 - Turkish
  u8"Davetler auto_accept_invite.txt tarafından kontrol ediliyor!",

	// 27 - Ukrainian
  u8"Запрошення контролюються auto_accept_invite.txt!",

	// 28 - Vietnamese
  u8"Lời mời được kiểm soát bởi auto_accept_invite.txt!",

	// 29 - Croatian
  u8"Pozivnice se kontroliraju datotekom auto_accept_invite.txt!",
  
  // 30 - Indonesian
  u8"Undangan dikendalikan oleh auto_accept_invite.txt!",
  

	// 31 - Malay
  u8"Jemputan dikawal oleh auto_accept_invite.txt!",
};

const char translationFpsCheckbox[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"FPS",

	// 1 - Arabic
  u8"FPS",

	// 2 - Bulgarian
  u8"FPS",

	// 3 - Simplified Chinese
  u8"FPS",

	// 4 - Traditional Chinese
  u8"FPS",

	// 5 - Czech
  u8"FPS",

	// 6 - Danish
  u8"FPS",

	// 7 - Dutch
  u8"FPS",

	// 8 - Finnish
  u8"FPS",

	// 9 - French
  u8"FPS",

	// 10 - German
  u8"FPS",

	// 11 - Greek
  u8"FPS",

	// 12 - Hungarian
  u8"FPS",

	// 13 - Italian
  u8"FPS",

	// 14 - Japanese
  u8"FPS",

	// 15 - Korean
  u8"FPS",

	// 16 - Norwegian
  u8"FPS",

	// 17 - Polish
  u8"FPS",

	// 18 - Portuguese
  u8"FPS",

	// 19 - Brazilian Portuguese
  u8"FPS",

	// 20 - Romanian
  u8"FPS",

	// 21 - Russian
  u8"FPS",

	// 22 - Spanish
  u8"FPS",

	// 23 - Latin American
  u8"FPS",

	// 24 - Swedish
  u8"FPS",

	// 25 - Thai
  u8"FPS",

	// 26 - Turkish
  u8"FPS",

	// 27 - Ukrainian
  u8"FPS",

	// 28 - Vietnamese
  u8"FPS",

	// 29 - Croatian
  u8"FPS",
  
  // 30 - Indonesian
  u8"FPS",
  

	// 31 - Malay
  u8"FPS",
};

const char translationFpsDisplay[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"FPS: ",

	// 1 - Arabic
  u8"FPS: ",

	// 2 - Bulgarian
  u8"FPS: ",

	// 3 - Simplified Chinese
  u8"FPS: ",

	// 4 - Traditional Chinese
  u8"FPS: ",

	// 5 - Czech
  u8"FPS: ",

	// 6 - Danish
  u8"FPS: ",

	// 7 - Dutch
  u8"FPS: ",

	// 8 - Finnish
  u8"FPS: ",

	// 9 - French
  u8"FPS: ",

	// 10 - German
  u8"FPS: ",

	// 11 - Greek
  u8"FPS: ",

	// 12 - Hungarian
  u8"FPS: ",

	// 13 - Italian
  u8"FPS: ",

	// 14 - Japanese
  u8"FPS: ",

	// 15 - Korean
  u8"FPS: ",

	// 16 - Norwegian
  u8"FPS: ",

	// 17 - Polish
  u8"FPS: ",

	// 18 - Portuguese
  u8"FPS: ",

	// 19 - Brazilian Portuguese
  u8"FPS: ",

	// 20 - Romanian
  u8"FPS: ",

	// 21 - Russian
  u8"FPS: ",

	// 22 - Spanish
  u8"FPS: ",

	// 23 - Latin American
  u8"FPS: ",

	// 24 - Swedish
  u8"FPS: ",

	// 25 - Thai
  u8"FPS: ",

	// 26 - Turkish
  u8"FPS: ",

	// 27 - Ukrainian
  u8"FPS: ",

	// 28 - Vietnamese
  u8"FPS: ",

	// 29 - Croatian
  u8"FPS: ",
  
  // 30 - Indonesian
  u8"FPS: ",
  

	// 31 - Malay
  u8"FPS: ",
};

const char translationFrametimeCheckbox[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Frametime",

	// 1 - Arabic
  u8"وقت الإطار",

	// 2 - Bulgarian
  u8"Време на кадър",

	// 3 - Simplified Chinese
  u8"帧时间",

	// 4 - Traditional Chinese
  u8"Frametime",

	// 5 - Czech
  u8"Frametime",

	// 6 - Danish
  u8"Frametime",

	// 7 - Dutch
  u8"Frametime",

	// 8 - Finnish
  u8"Frametime",

	// 9 - French
  u8"Frametime",

	// 10 - German
  u8"Frametime",

	// 11 - Greek
  u8"Χρόνος καρέ",

	// 12 - Hungarian
  u8"Képkockaidő",

	// 13 - Italian
  u8"Tempo frame",

	// 14 - Japanese
  u8"フレームタイム",

	// 15 - Korean
  u8"프레임 시간",

	// 16 - Norwegian
  u8"Bildetid",

	// 17 - Polish
  u8"Czas ramki",

	// 18 - Portuguese
  u8"Tempo de quadro",

	// 19 - Brazilian Portuguese
  u8"Tempo de quadro",

	// 20 - Romanian
  u8"Frametime",

	// 21 - Russian
  u8"Время кадра",

	// 22 - Spanish
  u8"Tiempo de fotograma",

	// 23 - Latin American
  u8"Tiempo de fotograma",

	// 24 - Swedish
  u8"Bildtid",

	// 25 - Thai
  u8"เวลาเฟรม",

	// 26 - Turkish
  u8"Frametime",

	// 27 - Ukrainian
  u8"Час кадру",

	// 28 - Vietnamese
  u8"Thời gian khung hình",

	// 29 - Croatian
  u8"Vrijeme kadra",
  
  // 30 - Indonesian
  u8"Waktu bingkai",
  

	// 31 - Malay
  u8"Masa Bingkai",
};

const char translationFrametimeDisplay[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"FRT: ",

	// 1 - Arabic
  u8"FRT: ",

	// 2 - Bulgarian
  u8"FRT: ",

	// 3 - Simplified Chinese
  u8"帧时间：",

	// 4 - Traditional Chinese
  u8"FRT: ",

	// 5 - Czech
  u8"FRT: ",

	// 6 - Danish
  u8"FRT: ",

	// 7 - Dutch
  u8"FRT: ",

	// 8 - Finnish
  u8"FRT: ",

	// 9 - French
  u8"FRT: ",

	// 10 - German
  u8"FRT: ",

	// 11 - Greek
  u8"FRT: ",

	// 12 - Hungarian
  u8"FRT: ",

	// 13 - Italian
  u8"FRT: ",

	// 14 - Japanese
  u8"FRT: ",

	// 15 - Korean
  u8"FRT: ",

	// 16 - Norwegian
  u8"FRT: ",

	// 17 - Polish
  u8"FRT: ",

	// 18 - Portuguese
  u8"FRT: ",

	// 19 - Brazilian Portuguese
  u8"FRT: ",

	// 20 - Romanian
  u8"FRT: ",

	// 21 - Russian
  u8"FRT: ",

	// 22 - Spanish
  u8"FRT: ",

	// 23 - Latin American
  u8"FRT: ",

	// 24 - Swedish
  u8"FRT: ",

	// 25 - Thai
  u8"FRT: ",

	// 26 - Turkish
  u8"FRT: ",

	// 27 - Ukrainian
  u8"FRT: ",

	// 28 - Vietnamese
  u8"FRT: ",

	// 29 - Croatian
  u8"FRT: ",
  
  // 30 - Indonesian
  u8"FRT: ",
  

	// 31 - Malay
  u8"FRT: ",
};

const char translationFrametimeUnitDisplay[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8" ms",

	// 1 - Arabic
  u8" ms",

	// 2 - Bulgarian
  u8" ms",

	// 3 - Simplified Chinese
  u8" ms",

	// 4 - Traditional Chinese
  u8" ms",

	// 5 - Czech
  u8" ms",

	// 6 - Danish
  u8" ms",

	// 7 - Dutch
  u8" ms",

	// 8 - Finnish
  u8" ms",

	// 9 - French
  u8" ms",

	// 10 - German
  u8" ms",

	// 11 - Greek
  u8" ms",

	// 12 - Hungarian
  u8" ms",

	// 13 - Italian
  u8" ms",

	// 14 - Japanese
  u8" ms",

	// 15 - Korean
  u8" ms",

	// 16 - Norwegian
  u8" ms",

	// 17 - Polish
  u8" ms",

	// 18 - Portuguese
  u8" ms",

	// 19 - Brazilian Portuguese
  u8" ms",

	// 20 - Romanian
  u8" ms",

	// 21 - Russian
  u8" мс",

	// 22 - Spanish
  u8" ms",

	// 23 - Latin American
  u8" ms",

	// 24 - Swedish
  u8" ms",

	// 25 - Thai
  u8" ms",

	// 26 - Turkish
  u8" ms",

	// 27 - Ukrainian
  u8" ms",

	// 28 - Vietnamese
  u8" ms",

	// 29 - Croatian
  u8" ms",
  
  // 30 - Indonesian
  u8" ms",
  

	// 31 - Malay
  u8" ms",
};

const char translationPlaytimeCheckbox[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"Playtime",

	// 1 - Arabic
  u8"وقت اللعب",

	// 2 - Bulgarian
  u8"Време за игра",

	// 3 - Simplified Chinese
  u8"游玩时间",

	// 4 - Traditional Chinese
  u8"Playtime",

	// 5 - Czech
  u8"Čas hraní",

	// 6 - Danish
  u8"Spilletid",

	// 7 - Dutch
  u8"Speeltijd",

	// 8 - Finnish
  u8"Peliaika",

	// 9 - French
  u8"Temps de jeu",

	// 10 - German
  u8"Spielzeit",

	// 11 - Greek
  u8"Χρόνος παιχνιδιού",

	// 12 - Hungarian
  u8"Játékidő",

	// 13 - Italian
  u8"Tempo di gioco",

	// 14 - Japanese
  u8"プレイ時間",

	// 15 - Korean
  u8"플레이 시간",

	// 16 - Norwegian
  u8"Spilletid",

	// 17 - Polish
  u8"Czas gry",

	// 18 - Portuguese
  u8"Tempo de jogo",

	// 19 - Brazilian Portuguese
  u8"Tempo de jogo",

	// 20 - Romanian
  u8"Timp de joc",

	// 21 - Russian
  u8"Время игры",

	// 22 - Spanish
  u8"Tiempo de juego",

	// 23 - Latin American
  u8"Tiempo de juego",

	// 24 - Swedish
  u8"Speltid",

	// 25 - Thai
  u8"เวลาเล่น",

	// 26 - Turkish
  u8"Oynama Süresi",

	// 27 - Ukrainian
  u8"Час гри",

	// 28 - Vietnamese
  u8"Thời gian chơi",

	// 29 - Croatian
  u8"Vrijeme igranja",
  
  // 30 - Indonesian
  u8"Waktu bermain",
  

	// 31 - Malay
  u8"Masa Bermain",
};

const char translationPlaytimeDisplay[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
	// 0 - English
  u8"PLT: ",

	// 1 - Arabic
  u8"PLT: ",

	// 2 - Bulgarian
  u8"PLT: ",

	// 3 - Simplified Chinese
  u8"游玩时间：",

	// 4 - Traditional Chinese
  u8"PLT: ",

	// 5 - Czech
  u8"PLT: ",

	// 6 - Danish
  u8"PLT: ",

	// 7 - Dutch
  u8"PLT: ",

	// 8 - Finnish
  u8"PLT: ",

	// 9 - French
  u8"TdJ: ",

	// 10 - German
  u8"PLT: ",

	// 11 - Greek
  u8"PLT: ",

	// 12 - Hungarian
  u8"PLT: ",

	// 13 - Italian
  u8"PLT: ",

	// 14 - Japanese
  u8"PLT: ",

	// 15 - Korean
  u8"PLT: ",

	// 16 - Norwegian
  u8"PLT: ",

	// 17 - Polish
  u8"PLT: ",

	// 18 - Portuguese
  u8"PLT: ",

	// 19 - Brazilian Portuguese
  u8"PLT: ",

	// 20 - Romanian
  u8"PLT: ",

	// 21 - Russian
  u8"PLT: ",

	// 22 - Spanish
  u8"PLT: ",

	// 23 - Latin American
  u8"PLT: ",

	// 24 - Swedish
  u8"PLT: ",

	// 25 - Thai
  u8"PLT: ",

	// 26 - Turkish
  u8"OS: ",

	// 27 - Ukrainian
  u8"PLT: ",

	// 28 - Vietnamese
  u8"PLT: ",

	// 29 - Croatian
  u8"PLT: ",
  
  // 30 - Indonesian
  u8"PLT: ",
  

	// 31 - Malay
  u8"PLT: ",
};

// New entries below keep only the English text; omitted language columns are
// zero-initialized and fall back to English via translation_get().

const char translationPerfStatsSettings[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Performance Stats Settings",
  u8"إعدادات إحصاءات الأداء",
  u8"Настройки на статистиките за производителност",
  u8"性能统计设置",
  u8"效能統計設定",
  u8"Nastavení statistik výkonu",
  u8"Indstillinger for ydelsesstatistik",
  u8"Prestatiestatistiek-instellingen",
  u8"Suorituskykytilastojen asetukset",
  u8"Paramètres des statistiques de performance",
  u8"Leistungsstatistik-Einstellungen",
  u8"Ρυθμίσεις στατιστικών απόδοσης",
  u8"Teljesítménystatisztika beállításai",
  u8"Impostazioni statistiche prestazioni",
  u8"パフォーマンス統計設定",
  u8"성능 통계 설정",
  u8"Innstillinger for ytelsesstatistikk",
  u8"Ustawienia statystyk wydajności",
  u8"Definições de estatísticas de desempenho",
  u8"Configurações de estatísticas de desempenho",
  u8"Setări statistici de performanță",
  u8"Настройки статистики производительности",
  u8"Configuración de estadísticas de rendimiento",
  u8"Configuración de estadísticas de rendimiento",
  u8"Inställningar för prestandastatistik",
  u8"การตั้งค่าสถิติประสิทธิภาพ",
  u8"Performans İstatistikleri Ayarları",
  u8"Налаштування статистики продуктивності",
  u8"Cài đặt thống kê hiệu suất",
  u8"Postavke statistike izvedbe",
  u8"Pengaturan statistik performa",
  u8"Tetapan Statistik Prestasi",
};

const char translationStatsDisplay[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Display",
  u8"العرض",
  u8"Показване",
  u8"显示",
  u8"顯示",
  u8"Zobrazení",
  u8"Visning",
  u8"Weergave",
  u8"Näyttö",
  u8"Affichage",
  u8"Anzeige",
  u8"Εμφάνιση",
  u8"Megjelenítés",
  u8"Visualizzazione",
  u8"表示",
  u8"표시",
  u8"Visning",
  u8"Wyświetlanie",
  u8"Exibição",
  u8"Exibição",
  u8"Afișare",
  u8"Отображение",
  u8"Pantalla",
  u8"Pantalla",
  u8"Visning",
  u8"การแสดงผล",
  u8"Görünüm",
  u8"Показ",
  u8"Hiển thị",
  u8"Prikaz",
  u8"Tampilan",
  u8"Paparan",
};

const char translationStatsGraphs[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Graphs",
  u8"الرسوم البيانية",
  u8"Графики",
  u8"图表",
  u8"圖表",
  u8"Grafy",
  u8"Grafer",
  u8"Grafieken",
  u8"Kaaviot",
  u8"Graphiques",
  u8"Diagramme",
  u8"Γραφήματα",
  u8"Grafikonok",
  u8"Grafici",
  u8"グラフ",
  u8"그래프",
  u8"Grafer",
  u8"Wykresy",
  u8"Gráficos",
  u8"Gráficos",
  u8"Grafice",
  u8"Графики",
  u8"Gráficos",
  u8"Gráficos",
  u8"Grafer",
  u8"กราฟ",
  u8"Grafikler",
  u8"Графіки",
  u8"Biểu đồ",
  u8"Grafovi",
  u8"Grafik",
  u8"Graf",
};

const char translationStatsFpsGraph[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"FPS Graph",
  u8"رسم FPS البياني",
  u8"График на FPS",
  u8"FPS 图表",
  u8"FPS 圖表",
  u8"Graf FPS",
  u8"FPS-graf",
  u8"FPS-grafiek",
  u8"FPS-kaavio",
  u8"Graphique FPS",
  u8"FPS-Diagramm",
  u8"Γράφημα FPS",
  u8"FPS-grafikon",
  u8"Grafico FPS",
  u8"FPSグラフ",
  u8"FPS 그래프",
  u8"FPS-graf",
  u8"Wykres FPS",
  u8"Gráfico de FPS",
  u8"Gráfico de FPS",
  u8"Grafic FPS",
  u8"График FPS",
  u8"Gráfico de FPS",
  u8"Gráfico de FPS",
  u8"FPS-graf",
  u8"กราฟ FPS",
  u8"FPS Grafiği",
  u8"Графік FPS",
  u8"Biểu đồ FPS",
  u8"Graf FPS",
  u8"Grafik FPS",
  u8"Graf FPS",
};

const char translationStatsFrametimeGraph[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Frametime Graph",
  u8"رسم وقت الإطار البياني",
  u8"График на времето на кадър",
  u8"帧时间图表",
  u8"畫面時間圖表",
  u8"Graf frametime",
  u8"Frametime-graf",
  u8"Frametime-grafiek",
  u8"Frametime-kaavio",
  u8"Graphique du temps d’image",
  u8"Frametime-Diagramm",
  u8"Γράφημα χρόνου καρέ",
  u8"Képkockaidő-grafikon",
  u8"Grafico tempo frame",
  u8"フレームタイムグラフ",
  u8"프레임 시간 그래프",
  u8"Bildetidsgraf",
  u8"Wykres czasu ramki",
  u8"Gráfico de tempo de quadro",
  u8"Gráfico de tempo de quadro",
  u8"Grafic frametime",
  u8"График времени кадра",
  u8"Gráfico de tiempo de fotograma",
  u8"Gráfico de tiempo de fotograma",
  u8"Bildtidsgraf",
  u8"กราฟเวลาเฟรม",
  u8"Kare Süresi Grafiği",
  u8"Графік часу кадру",
  u8"Biểu đồ thời gian khung hình",
  u8"Graf vremena kadra",
  u8"Grafik waktu bingkai",
  u8"Graf Masa Bingkai",
};

const char translationStatsGraphTimeframe[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Graph Timeframe",
  u8"النطاق الزمني للرسم",
  u8"Времеви диапазон на графика",
  u8"图表时间范围",
  u8"圖表時間範圍",
  u8"Časový rozsah grafu",
  u8"Grafperiode",
  u8"Grafiektijdsbereik",
  u8"Kaavion aikaikkuna",
  u8"Période du graphique",
  u8"Diagrammzeitraum",
  u8"Χρονικό εύρος γραφήματος",
  u8"Grafikon időtartama",
  u8"Intervallo grafico",
  u8"グラフの期間",
  u8"그래프 시간 범위",
  u8"Grafintervall",
  u8"Zakres wykresu",
  u8"Intervalo do gráfico",
  u8"Intervalo do gráfico",
  u8"Interval grafic",
  u8"Интервал графика",
  u8"Intervalo del gráfico",
  u8"Intervalo del gráfico",
  u8"Grafintervall",
  u8"ช่วงเวลาของกราฟ",
  u8"Grafik Zaman Aralığı",
  u8"Часовий діапазон графіка",
  u8"Khoảng thời gian biểu đồ",
  u8"Vremenski raspon grafa",
  u8"Rentang waktu grafik",
  u8"Tempoh Graf",
};

const char translationStatsSecondsFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%d sec",
  u8"%d ث",
  u8"%d с",
  u8"%d 秒",
  u8"%d 秒",
  u8"%d s",
  u8"%d s",
  u8"%d s",
  u8"%d s",
  u8"%d s",
  u8"%d s",
  u8"%d δ",
  u8"%d mp",
  u8"%d s",
  u8"%d秒",
  u8"%d초",
  u8"%d s",
  u8"%d s",
  u8"%d s",
  u8"%d s",
  u8"%d s",
  u8"%d с",
  u8"%d s",
  u8"%d s",
  u8"%d s",
  u8"%d วิ",
  u8"%d sn",
  u8"%d с",
  u8"%d giây",
  u8"%d s",
  u8"%d dtk",
  u8"%d saat",
};

const char translationStatsStatistics[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Statistics",
  u8"الإحصاءات",
  u8"Статистики",
  u8"统计",
  u8"統計",
  u8"Statistiky",
  u8"Statistik",
  u8"Statistieken",
  u8"Tilastot",
  u8"Statistiques",
  u8"Statistiken",
  u8"Στατιστικά",
  u8"Statisztikák",
  u8"Statistiche",
  u8"統計",
  u8"통계",
  u8"Statistikk",
  u8"Statystyki",
  u8"Estatísticas",
  u8"Estatísticas",
  u8"Statistici",
  u8"Статистика",
  u8"Estadísticas",
  u8"Estadísticas",
  u8"Statistik",
  u8"สถิติ",
  u8"İstatistikler",
  u8"Статистика",
  u8"Thống kê",
  u8"Statistika",
  u8"Statistik",
  u8"Statistik",
};

const char translationStatsMinMaxAvg[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Min / Max / Avg",
  u8"الأدنى / الأعلى / المتوسط",
  u8"Мин / Макс / Средно",
  u8"最小值 / 最大值 / 平均",
  u8"最小值 / 最大值 / 平均",
  u8"Min / Max / Prům",
  u8"Min / Maks / Gns",
  u8"Min / Max / Gem",
  u8"Min / Maks / Ka",
  u8"Min / Max / Moy",
  u8"Min / Max / Schnitt",
  u8"Ελάχ / Μέγ / Μέσο",
  u8"Min / Max / Átlag",
  u8"Min / Max / Media",
  u8"最小 / 最大 / 平均",
  u8"최소 / 최대 / 평균",
  u8"Min / Maks / Gj",
  u8"Min / Maks / Śr",
  u8"Mín / Máx / Méd",
  u8"Mín / Máx / Méd",
  u8"Min / Max / Med",
  u8"Мин / Макс / Сред",
  u8"Mín / Máx / Prom",
  u8"Mín / Máx / Prom",
  u8"Min / Max / Medel",
  u8"ต่ำสุด / สูงสุด / เฉลี่ย",
  u8"Min / Maks / Ort",
  u8"Мін / Макс / Сер",
  u8"Tối thiểu / Tối đa / Trung bình",
  u8"Min / Maks / Prosjek",
  u8"Min / Maks / Rata",
  u8"Min / Maks / Purata",
};

const char translationStatsP01Low[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"0.1% Low",
  u8"0.1% منخفض",
  u8"0,1% ниско",
  u8"0.1% 低帧",
  u8"0.1% 低幀",
  u8"0,1% nízké",
  u8"0,1% Lav",
  u8"0,1% Low",
  u8"0,1% matala",
  u8"0,1 % Bas",
  u8"0,1% Low",
  u8"0,1% χαμηλό",
  u8"0,1% alacsony",
  u8"0,1% basso",
  u8"0.1% 低",
  u8"0.1% 하위",
  u8"0,1% lav",
  u8"0,1% niski",
  u8"0,1% baixo",
  u8"0,1% baixo",
  u8"0,1% scăzut",
  u8"0,1% низк.",
  u8"0,1% bajo",
  u8"0,1% bajo",
  u8"0,1% låg",
  u8"0.1% ต่ำ",
  u8"0,1% Düşük",
  u8"0,1% низький",
  u8"0.1% thấp",
  u8"0,1% nisko",
  u8"0,1% rendah",
  u8"0.1% Rendah",
};

const char translationStatsP1Low[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"1% Low",
  u8"1% منخفض",
  u8"1% ниско",
  u8"1% 低帧",
  u8"1% 低幀",
  u8"1% nízké",
  u8"1% Lav",
  u8"1% Low",
  u8"1% matala",
  u8"1 % Bas",
  u8"1% Low",
  u8"1% χαμηλό",
  u8"1% alacsony",
  u8"1% basso",
  u8"1% 低",
  u8"1% 하위",
  u8"1% lav",
  u8"1% niski",
  u8"1% baixo",
  u8"1% baixo",
  u8"1% scăzut",
  u8"1% низк.",
  u8"1% bajo",
  u8"1% bajo",
  u8"1% låg",
  u8"1% ต่ำ",
  u8"1% Düşük",
  u8"1% низький",
  u8"1% thấp",
  u8"1% nisko",
  u8"1% rendah",
  u8"1% Rendah",
};

const char translationStatsP5Low[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"5% Low",
  u8"5% منخفض",
  u8"5% ниско",
  u8"5% 低帧",
  u8"5% 低幀",
  u8"5% nízké",
  u8"5% Lav",
  u8"5% Low",
  u8"5% matala",
  u8"5 % Bas",
  u8"5% Low",
  u8"5% χαμηλό",
  u8"5% alacsony",
  u8"5% basso",
  u8"5% 低",
  u8"5% 하위",
  u8"5% lav",
  u8"5% niski",
  u8"5% baixo",
  u8"5% baixo",
  u8"5% scăzut",
  u8"5% низк.",
  u8"5% bajo",
  u8"5% bajo",
  u8"5% låg",
  u8"5% ต่ำ",
  u8"5% Düşük",
  u8"5% низький",
  u8"5% thấp",
  u8"5% nisko",
  u8"5% rendah",
  u8"5% Rendah",
};

const char translationStatsFrametimeMinMaxAvgFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Min: %.1fms  Avg: %.1fms  Max: %.1fms",
  u8"الأدنى: %.1fms  المتوسط: %.1fms  الأعلى: %.1fms",
  u8"Мин: %.1fms  Средно: %.1fms  Макс: %.1fms",
  u8"最小值：%.1fms  平均：%.1fms  最大值：%.1fms",
  u8"最小值：%.1fms  平均：%.1fms  最大值：%.1fms",
  u8"Min: %.1fms  Prům: %.1fms  Max: %.1fms",
  u8"Min: %.1fms  Gns: %.1fms  Maks: %.1fms",
  u8"Min: %.1fms  Gem: %.1fms  Max: %.1fms",
  u8"Min: %.1fms  Ka: %.1fms  Maks: %.1fms",
  u8"Min : %.1fms  Moy : %.1fms  Max : %.1fms",
  u8"Min: %.1fms  Schnitt: %.1fms  Max: %.1fms",
  u8"Ελάχ: %.1fms  Μέσο: %.1fms  Μέγ: %.1fms",
  u8"Min: %.1fms  Átlag: %.1fms  Max: %.1fms",
  u8"Min: %.1fms  Media: %.1fms  Max: %.1fms",
  u8"最小: %.1fms  平均: %.1fms  最大: %.1fms",
  u8"최소: %.1fms  평균: %.1fms  최대: %.1fms",
  u8"Min: %.1fms  Gj: %.1fms  Maks: %.1fms",
  u8"Min: %.1fms  Śr: %.1fms  Maks: %.1fms",
  u8"Mín: %.1fms  Méd: %.1fms  Máx: %.1fms",
  u8"Mín: %.1fms  Méd: %.1fms  Máx: %.1fms",
  u8"Min: %.1fms  Med: %.1fms  Max: %.1fms",
  u8"Мин: %.1fms  Сред: %.1fms  Макс: %.1fms",
  u8"Mín: %.1fms  Prom: %.1fms  Máx: %.1fms",
  u8"Mín: %.1fms  Prom: %.1fms  Máx: %.1fms",
  u8"Min: %.1fms  Medel: %.1fms  Max: %.1fms",
  u8"ต่ำสุด: %.1fms  เฉลี่ย: %.1fms  สูงสุด: %.1fms",
  u8"Min: %.1fms  Ort: %.1fms  Maks: %.1fms",
  u8"Мін: %.1fms  Сер: %.1fms  Макс: %.1fms",
  u8"Tối thiểu: %.1fms  Trung bình: %.1fms  Tối đa: %.1fms",
  u8"Min: %.1fms  Prosjek: %.1fms  Maks: %.1fms",
  u8"Min: %.1fms  Rata: %.1fms  Maks: %.1fms",
  u8"Min: %.1fms  Purata: %.1fms  Maks: %.1fms",
};

const char translationStatsFpsMinMaxAvgFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Min: %.0f  Avg: %.0f  Max: %.0f",
  u8"الأدنى: %.0f  المتوسط: %.0f  الأعلى: %.0f",
  u8"Мин: %.0f  Средно: %.0f  Макс: %.0f",
  u8"最小值：%.0f  平均：%.0f  最大值：%.0f",
  u8"最小值：%.0f  平均：%.0f  最大值：%.0f",
  u8"Min: %.0f  Prům: %.0f  Max: %.0f",
  u8"Min: %.0f  Gns: %.0f  Maks: %.0f",
  u8"Min: %.0f  Gem: %.0f  Max: %.0f",
  u8"Min: %.0f  Ka: %.0f  Maks: %.0f",
  u8"Min : %.0f  Moy : %.0f  Max : %.0f",
  u8"Min: %.0f  Schnitt: %.0f  Max: %.0f",
  u8"Ελάχ: %.0f  Μέσο: %.0f  Μέγ: %.0f",
  u8"Min: %.0f  Átlag: %.0f  Max: %.0f",
  u8"Min: %.0f  Media: %.0f  Max: %.0f",
  u8"最小: %.0f  平均: %.0f  最大: %.0f",
  u8"최소: %.0f  평균: %.0f  최대: %.0f",
  u8"Min: %.0f  Gj: %.0f  Maks: %.0f",
  u8"Min: %.0f  Śr: %.0f  Maks: %.0f",
  u8"Mín: %.0f  Méd: %.0f  Máx: %.0f",
  u8"Mín: %.0f  Méd: %.0f  Máx: %.0f",
  u8"Min: %.0f  Med: %.0f  Max: %.0f",
  u8"Мин: %.0f  Сред: %.0f  Макс: %.0f",
  u8"Mín: %.0f  Prom: %.0f  Máx: %.0f",
  u8"Mín: %.0f  Prom: %.0f  Máx: %.0f",
  u8"Min: %.0f  Medel: %.0f  Max: %.0f",
  u8"ต่ำสุด: %.0f  เฉลี่ย: %.0f  สูงสุด: %.0f",
  u8"Min: %.0f  Ort: %.0f  Maks: %.0f",
  u8"Мін: %.0f  Сер: %.0f  Макс: %.0f",
  u8"Tối thiểu: %.0f  Trung bình: %.0f  Tối đa: %.0f",
  u8"Min: %.0f  Prosjek: %.0f  Maks: %.0f",
  u8"Min: %.0f  Rata: %.0f  Maks: %.0f",
  u8"Min: %.0f  Purata: %.0f  Maks: %.0f",
};

const char translationStatsFrametimeP01HighFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"0.1%% high: %.1fms",
  u8"0.1%% مرتفع: %.1fms",
  u8"0.1%% високо: %.1fms",
  u8"0.1%% 高帧：%.1fms",
  u8"0.1%% 高幀：%.1fms",
  u8"0.1%% vysoké: %.1fms",
  u8"0.1%% høj: %.1fms",
  u8"0.1%% hoog: %.1fms",
  u8"0.1%% korkea: %.1fms",
  u8"0.1%% élevé : %.1fms",
  u8"0.1%% hoch: %.1fms",
  u8"0.1%% υψηλό: %.1fms",
  u8"0.1%% magas: %.1fms",
  u8"0.1%% alto: %.1fms",
  u8"0.1%% 高: %.1fms",
  u8"0.1%% 상위: %.1fms",
  u8"0.1%% høy: %.1fms",
  u8"0.1%% wysoki: %.1fms",
  u8"0.1%% alto: %.1fms",
  u8"0.1%% alto: %.1fms",
  u8"0.1%% mare: %.1fms",
  u8"0.1%% высок.: %.1fms",
  u8"0.1%% alto: %.1fms",
  u8"0.1%% alto: %.1fms",
  u8"0.1%% hög: %.1fms",
  u8"0.1%% สูง: %.1fms",
  u8"0.1%% yüksek: %.1fms",
  u8"0.1%% високий: %.1fms",
  u8"0.1%% cao: %.1fms",
  u8"0.1%% visoko: %.1fms",
  u8"0.1%% tinggi: %.1fms",
  u8"0.1%% tinggi: %.1fms",
};

const char translationStatsFrametimeP1HighFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"1%% high: %.1fms",
  u8"1%% مرتفع: %.1fms",
  u8"1%% високо: %.1fms",
  u8"1%% 高帧：%.1fms",
  u8"1%% 高幀：%.1fms",
  u8"1%% vysoké: %.1fms",
  u8"1%% høj: %.1fms",
  u8"1%% hoog: %.1fms",
  u8"1%% korkea: %.1fms",
  u8"1%% élevé : %.1fms",
  u8"1%% hoch: %.1fms",
  u8"1%% υψηλό: %.1fms",
  u8"1%% magas: %.1fms",
  u8"1%% alto: %.1fms",
  u8"1%% 高: %.1fms",
  u8"1%% 상위: %.1fms",
  u8"1%% høy: %.1fms",
  u8"1%% wysoki: %.1fms",
  u8"1%% alto: %.1fms",
  u8"1%% alto: %.1fms",
  u8"1%% mare: %.1fms",
  u8"1%% высок.: %.1fms",
  u8"1%% alto: %.1fms",
  u8"1%% alto: %.1fms",
  u8"1%% hög: %.1fms",
  u8"1%% สูง: %.1fms",
  u8"1%% yüksek: %.1fms",
  u8"1%% високий: %.1fms",
  u8"1%% cao: %.1fms",
  u8"1%% visoko: %.1fms",
  u8"1%% tinggi: %.1fms",
  u8"1%% tinggi: %.1fms",
};

const char translationStatsFrametimeP5HighFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"5%% high: %.1fms",
  u8"5%% مرتفع: %.1fms",
  u8"5%% високо: %.1fms",
  u8"5%% 高帧：%.1fms",
  u8"5%% 高幀：%.1fms",
  u8"5%% vysoké: %.1fms",
  u8"5%% høj: %.1fms",
  u8"5%% hoog: %.1fms",
  u8"5%% korkea: %.1fms",
  u8"5%% élevé : %.1fms",
  u8"5%% hoch: %.1fms",
  u8"5%% υψηλό: %.1fms",
  u8"5%% magas: %.1fms",
  u8"5%% alto: %.1fms",
  u8"5%% 高: %.1fms",
  u8"5%% 상위: %.1fms",
  u8"5%% høy: %.1fms",
  u8"5%% wysoki: %.1fms",
  u8"5%% alto: %.1fms",
  u8"5%% alto: %.1fms",
  u8"5%% mare: %.1fms",
  u8"5%% высок.: %.1fms",
  u8"5%% alto: %.1fms",
  u8"5%% alto: %.1fms",
  u8"5%% hög: %.1fms",
  u8"5%% สูง: %.1fms",
  u8"5%% yüksek: %.1fms",
  u8"5%% високий: %.1fms",
  u8"5%% cao: %.1fms",
  u8"5%% visoko: %.1fms",
  u8"5%% tinggi: %.1fms",
  u8"5%% tinggi: %.1fms",
};

const char translationStatsFpsP01LowFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"0.1%% Low: %.0f",
  u8"0.1%% منخفض: %.0f",
  u8"0,1%% ниско: %.0f",
  u8"0.1%% 低帧：%.0f",
  u8"0.1%% 低幀：%.0f",
  u8"0,1%% nízké: %.0f",
  u8"0,1%% Lav: %.0f",
  u8"0,1%% Low: %.0f",
  u8"0,1%% matala: %.0f",
  u8"0,1 %% Bas : %.0f",
  u8"0,1%% Low: %.0f",
  u8"0,1%% χαμηλό: %.0f",
  u8"0,1%% alacsony: %.0f",
  u8"0,1%% basso: %.0f",
  u8"0.1%% 低: %.0f",
  u8"0.1%% 하위: %.0f",
  u8"0,1%% lav: %.0f",
  u8"0,1%% niski: %.0f",
  u8"0,1%% baixo: %.0f",
  u8"0,1%% baixo: %.0f",
  u8"0,1%% scăzut: %.0f",
  u8"0,1%% низк.: %.0f",
  u8"0,1%% bajo: %.0f",
  u8"0,1%% bajo: %.0f",
  u8"0,1%% låg: %.0f",
  u8"0.1%% ต่ำ: %.0f",
  u8"0,1%% Düşük: %.0f",
  u8"0,1%% низький: %.0f",
  u8"0.1%% thấp: %.0f",
  u8"0,1%% nisko: %.0f",
  u8"0,1%% rendah: %.0f",
  u8"0.1%% Rendah: %.0f",
};

const char translationStatsFpsP1LowFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"1%% Low: %.0f",
  u8"1%% منخفض: %.0f",
  u8"1%% ниско: %.0f",
  u8"1%% 低帧：%.0f",
  u8"1%% 低幀：%.0f",
  u8"1%% nízké: %.0f",
  u8"1%% Lav: %.0f",
  u8"1%% Low: %.0f",
  u8"1%% matala: %.0f",
  u8"1 %% Bas : %.0f",
  u8"1%% Low: %.0f",
  u8"1%% χαμηλό: %.0f",
  u8"1%% alacsony: %.0f",
  u8"1%% basso: %.0f",
  u8"1%% 低: %.0f",
  u8"1%% 하위: %.0f",
  u8"1%% lav: %.0f",
  u8"1%% niski: %.0f",
  u8"1%% baixo: %.0f",
  u8"1%% baixo: %.0f",
  u8"1%% scăzut: %.0f",
  u8"1%% низк.: %.0f",
  u8"1%% bajo: %.0f",
  u8"1%% bajo: %.0f",
  u8"1%% låg: %.0f",
  u8"1%% ต่ำ: %.0f",
  u8"1%% Düşük: %.0f",
  u8"1%% низький: %.0f",
  u8"1%% thấp: %.0f",
  u8"1%% nisko: %.0f",
  u8"1%% rendah: %.0f",
  u8"1%% Rendah: %.0f",
};

const char translationStatsFpsP5LowFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"5%% Low: %.0f",
  u8"5%% منخفض: %.0f",
  u8"5%% ниско: %.0f",
  u8"5%% 低帧：%.0f",
  u8"5%% 低幀：%.0f",
  u8"5%% nízké: %.0f",
  u8"5%% Lav: %.0f",
  u8"5%% Low: %.0f",
  u8"5%% matala: %.0f",
  u8"5 %% Bas : %.0f",
  u8"5%% Low: %.0f",
  u8"5%% χαμηλό: %.0f",
  u8"5%% alacsony: %.0f",
  u8"5%% basso: %.0f",
  u8"5%% 低: %.0f",
  u8"5%% 하위: %.0f",
  u8"5%% lav: %.0f",
  u8"5%% niski: %.0f",
  u8"5%% baixo: %.0f",
  u8"5%% baixo: %.0f",
  u8"5%% scăzut: %.0f",
  u8"5%% низк.: %.0f",
  u8"5%% bajo: %.0f",
  u8"5%% bajo: %.0f",
  u8"5%% låg: %.0f",
  u8"5%% ต่ำ: %.0f",
  u8"5%% Düşük: %.0f",
  u8"5%% низький: %.0f",
  u8"5%% thấp: %.0f",
  u8"5%% nisko: %.0f",
  u8"5%% rendah: %.0f",
  u8"5%% Rendah: %.0f",
};

const char translationOnline[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Online",
  u8"متصل",
  u8"Онлайн",
  u8"在线",
  u8"線上",
  u8"Online",
  u8"Online",
  u8"Online",
  u8"Verkossa",
  u8"En ligne",
  u8"Online",
  u8"Σε σύνδεση",
  u8"Online",
  u8"Online",
  u8"オンライン",
  u8"온라인",
  u8"På nett",
  u8"Online",
  u8"Online",
  u8"Online",
  u8"Conectat",
  u8"В сети",
  u8"En línea",
  u8"En línea",
  u8"Online",
  u8"ออนไลน์",
  u8"Çevrimiçi",
  u8"Онлайн",
  u8"Trực tuyến",
  u8"Online",
  u8"Daring",
  u8"Dalam Talian",
};

const char translationInGame[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"In Game",
  u8"في لعبة",
  u8"В игра",
  u8"游戏中",
  u8"遊戲中",
  u8"Ve hře",
  u8"I spil",
  u8"In game",
  u8"Pelissä",
  u8"En jeu",
  u8"Im Spiel",
  u8"Σε παιχνίδι",
  u8"Játékban",
  u8"In gioco",
  u8"ゲーム内",
  u8"게임 중",
  u8"I spill",
  u8"W grze",
  u8"No jogo",
  u8"No jogo",
  u8"În joc",
  u8"В игре",
  u8"En juego",
  u8"En juego",
  u8"I spel",
  u8"ในเกม",
  u8"Oyunda",
  u8"У грі",
  u8"Trong trò chơi",
  u8"U igri",
  u8"Dalam game",
  u8"Dalam Permainan",
};

const char translationInAnotherGame[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"In another game",
  u8"في لعبة أخرى",
  u8"В друга игра",
  u8"正在玩其他游戏",
  u8"正在玩其他遊戲",
  u8"V jiné hře",
  u8"I et andet spil",
  u8"In een andere game",
  u8"Toisessa pelissä",
  u8"Dans un autre jeu",
  u8"In einem anderen Spiel",
  u8"Σε άλλο παιχνίδι",
  u8"Egy másik játékban",
  u8"In un altro gioco",
  u8"別のゲーム",
  u8"다른 게임 중",
  u8"I et annet spill",
  u8"W innej grze",
  u8"Em outro jogo",
  u8"Em outro jogo",
  u8"Într-un alt joc",
  u8"В другой игре",
  u8"En otro juego",
  u8"En otro juego",
  u8"I ett annat spel",
  u8"ในเกมอื่น",
  u8"Başka bir oyunda",
  u8"В іншій грі",
  u8"Trong trò chơi khác",
  u8"U drugoj igri",
  u8"Di game lain",
  u8"Dalam permainan lain",
};

const char translationDifferentGame[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"(different game)",
  u8"(لعبة أخرى)",
  u8"(друга игра)",
  u8"（其他游戏）",
  u8"（其他遊戲）",
  u8"(jiná hra)",
  u8"(andet spil)",
  u8"(andere game)",
  u8"(toinen peli)",
  u8"(autre jeu)",
  u8"(anderes Spiel)",
  u8"(άλλο παιχνίδι)",
  u8"(másik játék)",
  u8"(gioco diverso)",
  u8"(別のゲーム)",
  u8"(다른 게임)",
  u8"(annet spill)",
  u8"(inna gra)",
  u8"(outro jogo)",
  u8"(outro jogo)",
  u8"(alt joc)",
  u8"(другая игра)",
  u8"(otro juego)",
  u8"(otro juego)",
  u8"(annat spel)",
  u8"(เกมอื่น)",
  u8"(farklı oyun)",
  u8"(інша гра)",
  u8"(trò chơi khác)",
  u8"(druga igra)",
  u8"(game lain)",
  u8"(permainan berbeza)",
};

const char translationPlayingAppFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Playing %s (AppID %u)",
  u8"يلعب %s (AppID %u)",
  u8"Играе %s (AppID %u)",
  u8"正在玩 %s（AppID %u）",
  u8"正在玩 %s（AppID %u）",
  u8"Hraje %s (AppID %u)",
  u8"Spiller %s (AppID %u)",
  u8"Speelt %s (AppID %u)",
  u8"Pelaa peliä %s (AppID %u)",
  u8"Joue à %s (AppID %u)",
  u8"Spielt %s (AppID %u)",
  u8"Παίζει %s (AppID %u)",
  u8"Játszik: %s (AppID %u)",
  u8"Sta giocando a %s (AppID %u)",
  u8"%s をプレイ中 (AppID %u)",
  u8"%s 플레이 중 (AppID %u)",
  u8"Spiller %s (AppID %u)",
  u8"Gra w %s (AppID %u)",
  u8"Jogando %s (AppID %u)",
  u8"Jogando %s (AppID %u)",
  u8"Joacă %s (AppID %u)",
  u8"Играет в %s (AppID %u)",
  u8"Jugando a %s (AppID %u)",
  u8"Jugando a %s (AppID %u)",
  u8"Spelar %s (AppID %u)",
  u8"กำลังเล่น %s (AppID %u)",
  u8"%s oynuyor (AppID %u)",
  u8"Грає в %s (AppID %u)",
  u8"Đang chơi %s (AppID %u)",
  u8"Igra %s (AppID %u)",
  u8"Bermain %s (AppID %u)",
  u8"Sedang bermain %s (AppID %u)",
};

const char translationPlayingAppIdFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Playing AppID %u",
  u8"يلعب AppID %u",
  u8"Играе AppID %u",
  u8"正在玩 AppID %u",
  u8"正在玩 AppID %u",
  u8"Hraje AppID %u",
  u8"Spiller AppID %u",
  u8"Speelt AppID %u",
  u8"Pelaa AppID %u",
  u8"Joue à l’AppID %u",
  u8"Spielt AppID %u",
  u8"Παίζει AppID %u",
  u8"Játszik: AppID %u",
  u8"Sta giocando ad AppID %u",
  u8"AppID %u をプレイ中",
  u8"AppID %u 플레이 중",
  u8"Spiller AppID %u",
  u8"Gra w AppID %u",
  u8"Jogando AppID %u",
  u8"Jogando AppID %u",
  u8"Joacă AppID %u",
  u8"Играет в AppID %u",
  u8"Jugando AppID %u",
  u8"Jugando AppID %u",
  u8"Spelar AppID %u",
  u8"กำลังเล่น AppID %u",
  u8"AppID %u oynuyor",
  u8"Грає в AppID %u",
  u8"Đang chơi AppID %u",
  u8"Igra AppID %u",
  u8"Bermain AppID %u",
  u8"Sedang bermain AppID %u",
};

const char translationIdFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"(ID: %llu)",
  u8"(المعرف: %llu)",
  u8"(ID: %llu)",
  u8"（ID：%llu）",
  u8"（ID：%llu）",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID : %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
  u8"(ID: %llu)",
};

const char translationUserStatusFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu（%d/%d - %s）",
  u8"%s - %llu（%d/%d - %s）",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
  u8"%s - %llu (%d/%d - %s)",
};

const char translationUserLobbyStatusFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu（%d/%d）",
  u8"%s - %llu（%d/%d）",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
  u8"%s - %llu (%d/%d)",
};

const char translationUserStatusShortFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
  u8"%s - %llu",
};

const char translationInLobbyFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"In Lobby - %llu (%d/%d)",
  u8"في اللوبي - %llu (%d/%d)",
  u8"В лоби - %llu (%d/%d)",
  u8"在大厅中 - %llu（%d/%d）",
  u8"在大廳中 - %llu（%d/%d）",
  u8"V lobby - %llu (%d/%d)",
  u8"I lobby - %llu (%d/%d)",
  u8"In lobby - %llu (%d/%d)",
  u8"Lobbissa - %llu (%d/%d)",
  u8"Dans le salon - %llu (%d/%d)",
  u8"In der Lobby - %llu (%d/%d)",
  u8"Σε lobby - %llu (%d/%d)",
  u8"Lobbyban - %llu (%d/%d)",
  u8"Nella lobby - %llu (%d/%d)",
  u8"ロビー内 - %llu (%d/%d)",
  u8"로비 내 - %llu (%d/%d)",
  u8"I lobby - %llu (%d/%d)",
  u8"W lobby - %llu (%d/%d)",
  u8"No lobby - %llu (%d/%d)",
  u8"No lobby - %llu (%d/%d)",
  u8"În lobby - %llu (%d/%d)",
  u8"В лобби - %llu (%d/%d)",
  u8"En la sala - %llu (%d/%d)",
  u8"En la sala - %llu (%d/%d)",
  u8"I lobby - %llu (%d/%d)",
  u8"อยู่ในล็อบบี้ - %llu (%d/%d)",
  u8"Lobide - %llu (%d/%d)",
  u8"У лобі - %llu (%d/%d)",
  u8"Trong sảnh - %llu (%d/%d)",
  u8"U lobiju - %llu (%d/%d)",
  u8"Di lobi - %llu (%d/%d)",
  u8"Dalam Lobi - %llu (%d/%d)",
};

const char translationInLobbyWithCountsFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"In Lobby (%d/%d) %s",
  u8"في اللوبي (%d/%d) %s",
  u8"В лоби (%d/%d) %s",
  u8"在大厅中（%d/%d）%s",
  u8"在大廳中（%d/%d）%s",
  u8"V lobby (%d/%d) %s",
  u8"I lobby (%d/%d) %s",
  u8"In lobby (%d/%d) %s",
  u8"Lobbissa (%d/%d) %s",
  u8"Dans le salon (%d/%d) %s",
  u8"In der Lobby (%d/%d) %s",
  u8"Σε lobby (%d/%d) %s",
  u8"Lobbyban (%d/%d) %s",
  u8"Nella lobby (%d/%d) %s",
  u8"ロビー内 (%d/%d) %s",
  u8"로비 내 (%d/%d) %s",
  u8"I lobby (%d/%d) %s",
  u8"W lobby (%d/%d) %s",
  u8"No lobby (%d/%d) %s",
  u8"No lobby (%d/%d) %s",
  u8"În lobby (%d/%d) %s",
  u8"В лобби (%d/%d) %s",
  u8"En la sala (%d/%d) %s",
  u8"En la sala (%d/%d) %s",
  u8"I lobby (%d/%d) %s",
  u8"อยู่ในล็อบบี้ (%d/%d) %s",
  u8"Lobide (%d/%d) %s",
  u8"У лобі (%d/%d) %s",
  u8"Trong sảnh (%d/%d) %s",
  u8"U lobiju (%d/%d) %s",
  u8"Di lobi (%d/%d) %s",
  u8"Dalam Lobi (%d/%d) %s",
};

const char translationHostingGame[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Hosting Game",
  u8"يستضيف لعبة",
  u8"Хост на игра",
  u8"正在主持游戏",
  u8"正在主持遊戲",
  u8"Hostuje hru",
  u8"Host-spil",
  u8"Host game",
  u8"Isännöi peliä",
  u8"Héberge une partie",
  u8"Hostet ein Spiel",
  u8"Φιλοξενία παιχνιδιού",
  u8"Játék hosztolása",
  u8"Ospita una partita",
  u8"ゲームをホスト中",
  u8"게임 호스팅 중",
  u8"Er vert for spill",
  u8"Hostuje grę",
  u8"Hospedando jogo",
  u8"Hospedando jogo",
  u8"Găzduiește un joc",
  u8"Хостинг игры",
  u8"Alojando partida",
  u8"Alojando partida",
  u8"Värd för spel",
  u8"กำลังโฮสต์เกม",
  u8"Oyun Barındırıyor",
  u8"Розміщує гру",
  u8"Đang tổ chức trò chơi",
  u8"Hostira igru",
  u8"Meng-host game",
  u8"Menghos Permainan",
};

const char translationLaunchFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Launch: %s",
  u8"تشغيل: %s",
  u8"Стартиране: %s",
  u8"启动：%s",
  u8"啟動：%s",
  u8"Spustit: %s",
  u8"Start: %s",
  u8"Starten: %s",
  u8"Käynnistä: %s",
  u8"Lancer : %s",
  u8"Starten: %s",
  u8"Εκκίνηση: %s",
  u8"Indítás: %s",
  u8"Avvia: %s",
  u8"起動: %s",
  u8"실행: %s",
  u8"Start: %s",
  u8"Uruchom: %s",
  u8"Iniciar: %s",
  u8"Iniciar: %s",
  u8"Lansează: %s",
  u8"Запуск: %s",
  u8"Iniciar: %s",
  u8"Iniciar: %s",
  u8"Starta: %s",
  u8"เปิดเกม: %s",
  u8"Başlat: %s",
  u8"Запуск: %s",
  u8"Khởi chạy: %s",
  u8"Pokreni: %s",
  u8"Jalankan: %s",
  u8"Lancar: %s",
};

const char translationInServer[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"In Server",
  u8"في الخادم",
  u8"В сървър",
  u8"在服务器中",
  u8"在伺服器中",
  u8"Na serveru",
  u8"På server",
  u8"Op server",
  u8"Palvelimella",
  u8"Sur un serveur",
  u8"Auf Server",
  u8"Σε διακομιστή",
  u8"Szerveren",
  u8"Su server",
  u8"サーバー内",
  u8"서버 내",
  u8"På server",
  u8"Na serwerze",
  u8"No servidor",
  u8"No servidor",
  u8"Pe server",
  u8"На сервере",
  u8"En servidor",
  u8"En servidor",
  u8"På server",
  u8"ในเซิร์ฟเวอร์",
  u8"Sunucuda",
  u8"На сервері",
  u8"Trong máy chủ",
  u8"Na poslužitelju",
  u8"Di server",
  u8"Dalam Pelayan",
};

const char translationInServerFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"In Server - %s",
  u8"في الخادم - %s",
  u8"В сървър - %s",
  u8"在服务器中 - %s",
  u8"在伺服器中 - %s",
  u8"Na serveru - %s",
  u8"På server - %s",
  u8"Op server - %s",
  u8"Palvelimella - %s",
  u8"Sur un serveur - %s",
  u8"Auf Server - %s",
  u8"Σε διακομιστή - %s",
  u8"Szerveren - %s",
  u8"Su server - %s",
  u8"サーバー内 - %s",
  u8"서버 내 - %s",
  u8"På server - %s",
  u8"Na serwerze - %s",
  u8"No servidor - %s",
  u8"No servidor - %s",
  u8"Pe server - %s",
  u8"На сервере - %s",
  u8"En servidor - %s",
  u8"En servidor - %s",
  u8"På server - %s",
  u8"ในเซิร์ฟเวอร์ - %s",
  u8"Sunucuda - %s",
  u8"На сервері - %s",
  u8"Trong máy chủ - %s",
  u8"Na poslužitelju - %s",
  u8"Di server - %s",
  u8"Dalam Pelayan - %s",
};

const char translationUnavailable[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"(unavailable)",
  u8"(غير متاح)",
  u8"(недостъпно)",
  u8"（不可用）",
  u8"（無法使用）",
  u8"(nedostupné)",
  u8"(utilgængelig)",
  u8"(niet beschikbaar)",
  u8"(ei saatavilla)",
  u8"(indisponible)",
  u8"(nicht verfügbar)",
  u8"(μη διαθέσιμο)",
  u8"(nem elérhető)",
  u8"(non disponibile)",
  u8"(利用不可)",
  u8"(사용 불가)",
  u8"(utilgjengelig)",
  u8"(niedostępne)",
  u8"(indisponível)",
  u8"(indisponível)",
  u8"(indisponibil)",
  u8"(недоступно)",
  u8"(no disponible)",
  u8"(no disponible)",
  u8"(otillgänglig)",
  u8"(ไม่พร้อมใช้งาน)",
  u8"(kullanılamıyor)",
  u8"(недоступно)",
  u8"(không khả dụng)",
  u8"(nedostupno)",
  u8"(tidak tersedia)",
  u8"(tidak tersedia)",
};

const char translationRangeFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"  Range: %s",
  u8"  النطاق: %s",
  u8"  Диапазон: %s",
  u8"  范围：%s",
  u8"  範圍：%s",
  u8"  Rozsah: %s",
  u8"  Interval: %s",
  u8"  Bereik: %s",
  u8"  Alue: %s",
  u8"  Plage : %s",
  u8"  Bereich: %s",
  u8"  Εύρος: %s",
  u8"  Tartomány: %s",
  u8"  Intervallo: %s",
  u8"  範囲: %s",
  u8"  범위: %s",
  u8"  Område: %s",
  u8"  Zakres: %s",
  u8"  Faixa: %s",
  u8"  Faixa: %s",
  u8"  Interval: %s",
  u8"  Диапазон: %s",
  u8"  Rango: %s",
  u8"  Rango: %s",
  u8"  Intervall: %s",
  u8"  ช่วง: %s",
  u8"  Aralık: %s",
  u8"  Діапазон: %s",
  u8"  Dải: %s",
  u8"  Raspon: %s",
  u8"  Rentang: %s",
  u8"  Julat: %s",
};

const char translationCopyIp[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Copy IP",
  u8"نسخ IP",
  u8"Копиране на IP",
  u8"复制 IP",
  u8"複製 IP",
  u8"Kopírovat IP",
  u8"Kopiér IP",
  u8"IP kopiëren",
  u8"Kopioi IP",
  u8"Copier l’IP",
  u8"IP kopieren",
  u8"Αντιγραφή IP",
  u8"IP másolása",
  u8"Copia IP",
  u8"IPをコピー",
  u8"IP 복사",
  u8"Kopier IP",
  u8"Kopiuj IP",
  u8"Copiar IP",
  u8"Copiar IP",
  u8"Copiază IP-ul",
  u8"Копировать IP",
  u8"Copiar IP",
  u8"Copiar IP",
  u8"Kopiera IP",
  u8"คัดลอก IP",
  u8"IP’yi Kopyala",
  u8"Копіювати IP",
  u8"Sao chép IP",
  u8"Kopiraj IP",
  u8"Salin IP",
  u8"Salin IP",
};

const char translationCopyName[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Copy Name",
  u8"نسخ الاسم",
  u8"Копиране на името",
  u8"复制名称",
  u8"複製名稱",
  u8"Kopírovat jméno",
  u8"Kopiér navn",
  u8"Naam kopiëren",
  u8"Kopioi nimi",
  u8"Copier le nom",
  u8"Namen kopieren",
  u8"Αντιγραφή ονόματος",
  u8"Név másolása",
  u8"Copia nome",
  u8"名前をコピー",
  u8"이름 복사",
  u8"Kopier navn",
  u8"Kopiuj nazwę",
  u8"Copiar nome",
  u8"Copiar nome",
  u8"Copiază numele",
  u8"Копировать имя",
  u8"Copiar nombre",
  u8"Copiar nombre",
  u8"Kopiera namn",
  u8"คัดลอกชื่อ",
  u8"Adı Kopyala",
  u8"Копіювати ім’я",
  u8"Sao chép tên",
  u8"Kopiraj ime",
  u8"Salin nama",
  u8"Salin Nama",
};

const char translationCopySteamId[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Copy Steam ID",
  u8"نسخ Steam ID",
  u8"Копиране на Steam ID",
  u8"复制 Steam ID",
  u8"複製 Steam ID",
  u8"Kopírovat Steam ID",
  u8"Kopiér Steam-ID",
  u8"Steam-ID kopiëren",
  u8"Kopioi Steam-ID",
  u8"Copier l’ID Steam",
  u8"Steam-ID kopieren",
  u8"Αντιγραφή Steam ID",
  u8"Steam ID másolása",
  u8"Copia Steam ID",
  u8"Steam IDをコピー",
  u8"Steam ID 복사",
  u8"Kopier Steam-ID",
  u8"Kopiuj Steam ID",
  u8"Copiar Steam ID",
  u8"Copiar Steam ID",
  u8"Copiază Steam ID",
  u8"Копировать Steam ID",
  u8"Copiar Steam ID",
  u8"Copiar Steam ID",
  u8"Kopiera Steam-ID",
  u8"คัดลอก Steam ID",
  u8"Steam ID’yi Kopyala",
  u8"Копіювати Steam ID",
  u8"Sao chép Steam ID",
  u8"Kopiraj Steam ID",
  u8"Salin Steam ID",
  u8"Salin Steam ID",
};

const char translationCopyLobbyId[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Copy Lobby ID",
  u8"نسخ معرف اللوبي",
  u8"Копиране на ID на лобито",
  u8"复制大厅 ID",
  u8"複製大廳 ID",
  u8"Kopírovat ID lobby",
  u8"Kopiér lobby-ID",
  u8"Lobby-ID kopiëren",
  u8"Kopioi lobbi-ID",
  u8"Copier l’ID du salon",
  u8"Lobby-ID kopieren",
  u8"Αντιγραφή ID lobby",
  u8"Lobby ID másolása",
  u8"Copia ID lobby",
  u8"ロビーIDをコピー",
  u8"로비 ID 복사",
  u8"Kopier lobby-ID",
  u8"Kopiuj ID lobby",
  u8"Copiar ID do lobby",
  u8"Copiar ID do lobby",
  u8"Copiază ID-ul lobby-ului",
  u8"Копировать ID лобби",
  u8"Copiar ID de sala",
  u8"Copiar ID de sala",
  u8"Kopiera lobby-ID",
  u8"คัดลอก ID ล็อบบี้",
  u8"Lobi ID’sini Kopyala",
  u8"Копіювати ID лобі",
  u8"Sao chép ID sảnh",
  u8"Kopiraj ID lobija",
  u8"Salin ID lobi",
  u8"Salin ID Lobi",
};

const char translationAcceptInvite[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Accept Invite",
  u8"قبول الدعوة",
  u8"Приемане на поканата",
  u8"接受邀请",
  u8"接受邀請",
  u8"Přijmout pozvánku",
  u8"Accepter invitation",
  u8"Uitnodiging accepteren",
  u8"Hyväksy kutsu",
  u8"Accepter l’invitation",
  u8"Einladung annehmen",
  u8"Αποδοχή πρόσκλησης",
  u8"Meghívó elfogadása",
  u8"Accetta invito",
  u8"招待を承諾",
  u8"초대 수락",
  u8"Godta invitasjon",
  u8"Akceptuj zaproszenie",
  u8"Aceitar convite",
  u8"Aceitar convite",
  u8"Acceptă invitația",
  u8"Принять приглашение",
  u8"Aceptar invitación",
  u8"Aceptar invitación",
  u8"Acceptera inbjudan",
  u8"ยอมรับคำเชิญ",
  u8"Daveti Kabul Et",
  u8"Прийняти запрошення",
  u8"Chấp nhận lời mời",
  u8"Prihvati pozivnicu",
  u8"Terima undangan",
  u8"Terima Jemputan",
};

const char translationKickFromLobby[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Kick from Lobby",
  u8"طرد من اللوبي",
  u8"Изгонване от лобито",
  u8"踢出大厅",
  u8"踢出大廳",
  u8"Vyhodit z lobby",
  u8"Spark ud af lobby",
  u8"Uit lobby verwijderen",
  u8"Poista lobbista",
  u8"Expulser du salon",
  u8"Aus Lobby entfernen",
  u8"Αποβολή από το lobby",
  u8"Kirúgás a lobbyból",
  u8"Espelli dalla lobby",
  u8"ロビーからキック",
  u8"로비에서 추방",
  u8"Spark ut av lobby",
  u8"Wyrzuć z lobby",
  u8"Expulsar do lobby",
  u8"Expulsar do lobby",
  u8"Dă afară din lobby",
  u8"Исключить из лобби",
  u8"Expulsar de la sala",
  u8"Expulsar de la sala",
  u8"Sparka ut från lobby",
  u8"เตะออกจากล็อบบี้",
  u8"Lobiden At",
  u8"Вилучити з лобі",
  u8"Đá khỏi sảnh",
  u8"Izbaci iz lobija",
  u8"Keluarkan dari lobi",
  u8"Keluarkan dari Lobi",
};

const char translationRemoveAllFromLobby[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Remove All from Lobby",
  u8"إزالة الجميع من اللوبي",
  u8"Премахване на всички от лобито",
  u8"移出大厅中的所有玩家",
  u8"移出大廳中的所有玩家",
  u8"Odstranit všechny z lobby",
  u8"Fjern alle fra lobby",
  u8"Iedereen uit lobby verwijderen",
  u8"Poista kaikki lobbista",
  u8"Retirer tout le monde du salon",
  u8"Alle aus der Lobby entfernen",
  u8"Αφαίρεση όλων από το lobby",
  u8"Mindenki eltávolítása a lobbyból",
  u8"Rimuovi tutti dalla lobby",
  u8"全員をロビーから削除",
  u8"모두 로비에서 제거",
  u8"Fjern alle fra lobby",
  u8"Usuń wszystkich z lobby",
  u8"Remover todos do lobby",
  u8"Remover todos do lobby",
  u8"Elimină pe toți din lobby",
  u8"Удалить всех из лобби",
  u8"Sacar a todos de la sala",
  u8"Sacar a todos de la sala",
  u8"Ta bort alla från lobby",
  u8"ลบทุกคนออกจากล็อบบี้",
  u8"Herkesi Lobiden Çıkar",
  u8"Вилучити всіх з лобі",
  u8"Xóa tất cả khỏi sảnh",
  u8"Ukloni sve iz lobija",
  u8"Hapus semua dari lobi",
  u8"Buang Semua daripada Lobi",
};

const char translationLeaveLobby[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Leave Lobby",
  u8"مغادرة اللوبي",
  u8"Напускане на лобито",
  u8"离开大厅",
  u8"離開大廳",
  u8"Opustit lobby",
  u8"Forlad lobby",
  u8"Lobby verlaten",
  u8"Poistu lobbista",
  u8"Quitter le salon",
  u8"Lobby verlassen",
  u8"Έξοδος από το lobby",
  u8"Lobby elhagyása",
  u8"Lascia lobby",
  u8"ロビーを退出",
  u8"로비 나가기",
  u8"Forlat lobby",
  u8"Opuść lobby",
  u8"Sair do lobby",
  u8"Sair do lobby",
  u8"Părăsește lobby-ul",
  u8"Покинуть лобби",
  u8"Salir de la sala",
  u8"Salir de la sala",
  u8"Lämna lobby",
  u8"ออกจากล็อบบี้",
  u8"Lobiden Ayrıl",
  u8"Покинути лобі",
  u8"Rời sảnh",
  u8"Napusti lobi",
  u8"Tinggalkan lobi",
  u8"Tinggalkan Lobi",
};

const char translationRequestToJoin[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Request to Join",
  u8"طلب الانضمام",
  u8"Заявка за присъединяване",
  u8"请求加入",
  u8"要求加入",
  u8"Požádat o připojení",
  u8"Anmod om at deltage",
  u8"Verzoek om deel te nemen",
  u8"Pyydä liittymistä",
  u8"Demander à rejoindre",
  u8"Beitritt anfordern",
  u8"Αίτημα συμμετοχής",
  u8"Csatlakozási kérés",
  u8"Chiedi di unirti",
  u8"参加をリクエスト",
  u8"참가 요청",
  u8"Be om å bli med",
  u8"Poproś o dołączenie",
  u8"Solicitar entrada",
  u8"Solicitar entrada",
  u8"Cere să te alături",
  u8"Запросить вступление",
  u8"Solicitar unirse",
  u8"Solicitar unirse",
  u8"Begär att gå med",
  u8"ขอเข้าร่วม",
  u8"Katılma İsteği Gönder",
  u8"Запросити приєднання",
  u8"Yêu cầu tham gia",
  u8"Zatraži pridruživanje",
  u8"Minta bergabung",
  u8"Minta Sertai",
};

const char translationOpenChat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Open Chat",
  u8"فتح الدردشة",
  u8"Отваряне на чата",
  u8"打开聊天",
  u8"開啟聊天",
  u8"Otevřít chat",
  u8"Åbn chat",
  u8"Chat openen",
  u8"Avaa chat",
  u8"Ouvrir le chat",
  u8"Chat öffnen",
  u8"Άνοιγμα συνομιλίας",
  u8"Csevegés megnyitása",
  u8"Apri chat",
  u8"チャットを開く",
  u8"채팅 열기",
  u8"Åpne chat",
  u8"Otwórz czat",
  u8"Abrir chat",
  u8"Abrir chat",
  u8"Deschide chatul",
  u8"Открыть чат",
  u8"Abrir chat",
  u8"Abrir chat",
  u8"Öppna chatt",
  u8"เปิดแชท",
  u8"Sohbeti Aç",
  u8"Відкрити чат",
  u8"Mở trò chuyện",
  u8"Otvori chat",
  u8"Buka obrolan",
  u8"Buka Sembang",
};

const char translationUnpin[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Unpin",
  u8"إلغاء التثبيت",
  u8"Откачване",
  u8"取消固定",
  u8"取消釘選",
  u8"Odpnout",
  u8"Frigør",
  u8"Losmaken",
  u8"Irrota",
  u8"Détacher",
  u8"Lösen",
  u8"Ξεκαρφίτσωμα",
  u8"Rögzítés feloldása",
  u8"Rimuovi fissaggio",
  u8"ピンを解除",
  u8"고정 해제",
  u8"Løsne",
  u8"Odepnij",
  u8"Desafixar",
  u8"Desafixar",
  u8"Anulează fixarea",
  u8"Открепить",
  u8"Desanclar",
  u8"Desanclar",
  u8"Släpp",
  u8"เลิกปักหมุด",
  u8"Sabitlemeyi Kaldır",
  u8"Скасувати закріплення",
  u8"Bỏ ghim",
  u8"Otkvači",
  u8"Lepas sematan",
  u8"Nyahsemat",
};

const char translationTakeScreenshot[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Take Screenshot",
  u8"التقاط لقطة شاشة",
  u8"Направете снимка",
  u8"截图",
  u8"擷取畫面",
  u8"Pořídit snímek",
  u8"Tag skærmbillede",
  u8"Screenshot maken",
  u8"Ota kuvakaappaus",
  u8"Prendre une capture",
  u8"Screenshot aufnehmen",
  u8"Λήψη στιγμιότυπου",
  u8"Képernyőkép készítése",
  u8"Fai screenshot",
  u8"スクリーンショットを撮る",
  u8"스크린샷 찍기",
  u8"Ta skjermbilde",
  u8"Zrób zrzut ekranu",
  u8"Capturar ecrã",
  u8"Capturar tela",
  u8"Fă o captură",
  u8"Сделать снимок",
  u8"Tomar captura",
  u8"Tomar captura",
  u8"Ta skärmbild",
  u8"จับภาพหน้าจอ",
  u8"Ekran Görüntüsü Al",
  u8"Зробити знімок",
  u8"Chụp ảnh màn hình",
  u8"Snimi zaslon",
  u8"Ambil tangkapan layar",
  u8"Ambil Syot Layar",
};

const char translationLoading[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Loading...",
  u8"جارٍ التحميل...",
  u8"Зареждане...",
  u8"正在加载...",
  u8"正在載入...",
  u8"Načítání...",
  u8"Indlæser...",
  u8"Laden...",
  u8"Ladataan...",
  u8"Chargement...",
  u8"Laden...",
  u8"Φόρτωση...",
  u8"Betöltés...",
  u8"Caricamento...",
  u8"読み込み中...",
  u8"불러오는 중...",
  u8"Laster...",
  u8"Ładowanie...",
  u8"Carregando...",
  u8"Carregando...",
  u8"Se încarcă...",
  u8"Загрузка...",
  u8"Cargando...",
  u8"Cargando...",
  u8"Laddar...",
  u8"กำลังโหลด...",
  u8"Yükleniyor...",
  u8"Завантаження...",
  u8"Đang tải...",
  u8"Učitavanje...",
  u8"Memuat...",
  u8"Sedang memuatkan...",
};

const char translationSendShort[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Send",
  u8"إرسال",
  u8"Изпращане",
  u8"发送",
  u8"傳送",
  u8"Odeslat",
  u8"Send",
  u8"Verzenden",
  u8"Lähetä",
  u8"Envoyer",
  u8"Senden",
  u8"Αποστολή",
  u8"Küldés",
  u8"Invia",
  u8"送信",
  u8"보내기",
  u8"Send",
  u8"Wyślij",
  u8"Enviar",
  u8"Enviar",
  u8"Trimite",
  u8"Отправить",
  u8"Enviar",
  u8"Enviar",
  u8"Skicka",
  u8"ส่ง",
  u8"Gönder",
  u8"Надіслати",
  u8"Gửi",
  u8"Pošalji",
  u8"Kirim",
  u8"Hantar",
};

const char translationNoMessagesYet[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"No messages yet.",
  u8"لا توجد رسائل بعد.",
  u8"Все още няма съобщения.",
  u8"尚无消息。",
  u8"尚無訊息。",
  u8"Zatím žádné zprávy.",
  u8"Ingen beskeder endnu.",
  u8"Nog geen berichten.",
  u8"Ei viestejä vielä.",
  u8"Aucun message pour le moment.",
  u8"Noch keine Nachrichten.",
  u8"Δεν υπάρχουν ακόμη μηνύματα.",
  u8"Még nincsenek üzenetek.",
  u8"Ancora nessun messaggio.",
  u8"メッセージはまだありません。",
  u8"아직 메시지가 없습니다.",
  u8"Ingen meldinger ennå.",
  u8"Brak wiadomości.",
  u8"Ainda não há mensagens.",
  u8"Ainda não há mensagens.",
  u8"Încă nu există mesaje.",
  u8"Сообщений пока нет.",
  u8"Aún no hay mensajes.",
  u8"Aún no hay mensajes.",
  u8"Inga meddelanden ännu.",
  u8"ยังไม่มีข้อความ",
  u8"Henüz mesaj yok.",
  u8"Повідомлень ще немає.",
  u8"Chưa có tin nhắn.",
  u8"Još nema poruka.",
  u8"Belum ada pesan.",
  u8"Belum ada mesej.",
};

const char translationNotInLobby[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Not in a lobby.",
  u8"أنت لست في لوبي.",
  u8"Не сте в лоби.",
  u8"当前不在大厅中。",
  u8"目前不在大廳中。",
  u8"Nejsi v lobby.",
  u8"Du er ikke i en lobby.",
  u8"Je bent niet in een lobby.",
  u8"Et ole lobbissa.",
  u8"Vous n’êtes pas dans un salon.",
  u8"Du bist in keiner Lobby.",
  u8"Δεν βρίσκεστε σε lobby.",
  u8"Nem vagy lobbyban.",
  u8"Non sei in una lobby.",
  u8"ロビーに参加していません。",
  u8"로비에 있지 않습니다.",
  u8"Du er ikke i en lobby.",
  u8"Nie jesteś w lobby.",
  u8"Você não está em um lobby.",
  u8"Você não está em um lobby.",
  u8"Nu ești într-un lobby.",
  u8"Вы не в лобби.",
  u8"No estás en una sala.",
  u8"No estás en una sala.",
  u8"Du är inte i en lobby.",
  u8"คุณไม่ได้อยู่ในล็อบบี้",
  u8"Lobide değilsiniz.",
  u8"Ви не в лобі.",
  u8"Bạn không ở trong sảnh.",
  u8"Niste u lobiju.",
  u8"Anda tidak berada di lobi.",
  u8"Tidak dalam lobi.",
};

const char translationMembersFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Members (%d):",
  u8"الأعضاء (%d):",
  u8"Членове (%d):",
  u8"成员（%d）：",
  u8"成員（%d）：",
  u8"Členové (%d):",
  u8"Medlemmer (%d):",
  u8"Leden (%d):",
  u8"Jäsenet (%d):",
  u8"Membres (%d) :",
  u8"Mitglieder (%d):",
  u8"Μέλη (%d):",
  u8"Tagok (%d):",
  u8"Membri (%d):",
  u8"メンバー (%d):",
  u8"멤버 (%d):",
  u8"Medlemmer (%d):",
  u8"Członkowie (%d):",
  u8"Membros (%d):",
  u8"Membros (%d):",
  u8"Membri (%d):",
  u8"Участники (%d):",
  u8"Miembros (%d):",
  u8"Miembros (%d):",
  u8"Medlemmar (%d):",
  u8"สมาชิก (%d):",
  u8"Üyeler (%d):",
  u8"Учасники (%d):",
  u8"Thành viên (%d):",
  u8"Članovi (%d):",
  u8"Anggota (%d):",
  u8"Ahli (%d):",
};

const char translationNoFriendsOnline[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"No friends online.",
  u8"لا يوجد أصدقاء متصلون.",
  u8"Няма приятели онлайн.",
  u8"没有在线的好友。",
  u8"沒有線上好友。",
  u8"Žádní přátelé nejsou online.",
  u8"Ingen venner online.",
  u8"Geen vrienden online.",
  u8"Ei kavereita verkossa.",
  u8"Aucun ami en ligne.",
  u8"Keine Freunde online.",
  u8"Κανένας φίλος σε σύνδεση.",
  u8"Nincs elérhető barát.",
  u8"Nessun amico online.",
  u8"オンラインのフレンドはいません。",
  u8"온라인 친구가 없습니다.",
  u8"Ingen venner på nett.",
  u8"Brak znajomych online.",
  u8"Nenhum amigo online.",
  u8"Nenhum amigo online.",
  u8"Niciun prieten conectat.",
  u8"Нет друзей в сети.",
  u8"No hay amigos en línea.",
  u8"No hay amigos en línea.",
  u8"Inga vänner online.",
  u8"ไม่มีเพื่อนออนไลน์",
  u8"Çevrimiçi arkadaş yok.",
  u8"Немає друзів онлайн.",
  u8"Không có bạn bè trực tuyến.",
  u8"Nema prijatelja online.",
  u8"Tidak ada teman yang daring.",
  u8"Tiada rakan dalam talian.",
};

const char translationSelectFriendToChat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Select a friend to start chatting:",
  u8"اختر صديقًا لبدء محادثة:",
  u8"Изберете приятел, за да започнете разговор:",
  u8"选择好友开始聊天：",
  u8"選擇好友開始聊天：",
  u8"Vyber přítele pro zahájení chatu:",
  u8"Vælg en ven for at begynde at chatte:",
  u8"Selecteer een vriend om te chatten:",
  u8"Valitse kaveri aloittaaksesi chatin:",
  u8"Sélectionnez un ami pour commencer à discuter :",
  u8"Wähle einen Freund aus, um zu chatten:",
  u8"Επιλέξτε έναν φίλο για να ξεκινήσετε συνομιλία:",
  u8"Válassz egy barátot a csevegéshez:",
  u8"Seleziona un amico per iniziare a chattare:",
  u8"会話するフレンドを選択してください:",
  u8"대화할 친구를 선택하세요:",
  u8"Velg en venn for å begynne å chatte:",
  u8"Wybierz znajomego, aby zacząć rozmowę:",
  u8"Selecione um amigo para começar a conversar:",
  u8"Selecione um amigo para começar a conversar:",
  u8"Selectează un prieten pentru a începe conversația:",
  u8"Выберите друга, чтобы начать чат:",
  u8"Selecciona un amigo para empezar a chatear:",
  u8"Selecciona un amigo para empezar a chatear:",
  u8"Välj en vän för att börja chatta:",
  u8"เลือกเพื่อนเพื่อเริ่มการสนทนา:",
  u8"Sohbete başlamak için bir arkadaş seçin:",
  u8"Виберіть друга, щоб почати розмову:",
  u8"Chọn một người bạn để bắt đầu trò chuyện:",
  u8"Odaberite prijatelja za početak chata:",
  u8"Pilih teman untuk memulai percakapan:",
  u8"Pilih rakan untuk mula bersembang:",
};

const char translationLobbyChat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Lobby Chat",
  u8"دردشة اللوبي",
  u8"Чат на лобито",
  u8"大厅聊天",
  u8"大廳聊天",
  u8"Chat lobby",
  u8"Lobbychat",
  u8"Lobbychat",
  u8"Lobbin chat",
  u8"Chat du salon",
  u8"Lobby-Chat",
  u8"Συνομιλία lobby",
  u8"Lobby csevegés",
  u8"Chat lobby",
  u8"ロビーチャット",
  u8"로비 채팅",
  u8"Lobbychat",
  u8"Czat lobby",
  u8"Chat do lobby",
  u8"Chat do lobby",
  u8"Chat lobby",
  u8"Чат лобби",
  u8"Chat de sala",
  u8"Chat de sala",
  u8"Lobbychatt",
  u8"แชทล็อบบี้",
  u8"Lobi Sohbeti",
  u8"Чат лобі",
  u8"Trò chuyện sảnh",
  u8"Chat lobija",
  u8"Obrolan lobi",
  u8"Sembang Lobi",
};

const char translationNetworks[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Networks",
  u8"الشبكات",
  u8"Мрежи",
  u8"网络",
  u8"網路",
  u8"Sítě",
  u8"Netværk",
  u8"Netwerken",
  u8"Verkot",
  u8"Réseaux",
  u8"Netzwerke",
  u8"Δίκτυα",
  u8"Hálózatok",
  u8"Reti",
  u8"ネットワーク",
  u8"네트워크",
  u8"Nettverk",
  u8"Sieci",
  u8"Redes",
  u8"Redes",
  u8"Rețele",
  u8"Сети",
  u8"Redes",
  u8"Redes",
  u8"Nätverk",
  u8"เครือข่าย",
  u8"Ağlar",
  u8"Мережі",
  u8"Mạng",
  u8"Mreže",
  u8"Jaringan",
  u8"Rangkaian",
};

const char translationYouTag[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"[You]",
  u8"[أنت]",
  u8"[Вие]",
  u8"[你]",
  u8"[你]",
  u8"[Ty]",
  u8"[Dig]",
  u8"[Jij]",
  u8"[Sinä]",
  u8"[Vous]",
  u8"[Du]",
  u8"[Εσείς]",
  u8"[Te]",
  u8"[Tu]",
  u8"[あなた]",
  u8"[나]",
  u8"[Deg]",
  u8"[Ty]",
  u8"[Você]",
  u8"[Você]",
  u8"[Tu]",
  u8"[Вы]",
  u8"[Tú]",
  u8"[Tú]",
  u8"[Du]",
  u8"[คุณ]",
  u8"[Siz]",
  u8"[Ви]",
  u8"[Bạn]",
  u8"[Ti]",
  u8"[Anda]",
  u8"[Anda]",
};

const char translationNoUsersDetected[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"  (no users detected)",
  u8"  (لم يتم اكتشاف مستخدمين)",
  u8"  (не са открити потребители)",
  u8"  （未检测到用户）",
  u8"  （未偵測到使用者）",
  u8"  (nebyli zjištěni žádní uživatelé)",
  u8"  (ingen brugere fundet)",
  u8"  (geen gebruikers gedetecteerd)",
  u8"  (käyttäjiä ei havaittu)",
  u8"  (aucun utilisateur détecté)",
  u8"  (keine Benutzer erkannt)",
  u8"  (δεν εντοπίστηκαν χρήστες)",
  u8"  (nem észlelhető felhasználó)",
  u8"  (nessun utente rilevato)",
  u8"  (ユーザーが検出されませんでした)",
  u8"  (감지된 사용자가 없습니다)",
  u8"  (ingen brukere oppdaget)",
  u8"  (nie wykryto użytkowników)",
  u8"  (nenhum utilizador detectado)",
  u8"  (nenhum usuário detectado)",
  u8"  (nu s-au detectat utilizatori)",
  u8"  (пользователи не обнаружены)",
  u8"  (no se detectaron usuarios)",
  u8"  (no se detectaron usuarios)",
  u8"  (inga användare hittades)",
  u8"  (ไม่พบผู้ใช้)",
  u8"  (kullanıcı algılanmadı)",
  u8"  (користувачів не виявлено)",
  u8"  (không phát hiện người dùng)",
  u8"  (nije otkriven nijedan korisnik)",
  u8"  (tidak ada pengguna terdeteksi)",
  u8"  (tiada pengguna dikesan)",
};

const char translationNoNetworkAdapters[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"No network adapters detected",
  u8"لم يتم اكتشاف محولات شبكة",
  u8"Не са открити мрежови адаптери",
  u8"未检测到网络适配器",
  u8"未偵測到網路介面卡",
  u8"Nebyly zjištěny žádné síťové adaptéry",
  u8"Ingen netværksadaptere fundet",
  u8"Geen netwerkadapters gedetecteerd",
  u8"Verkkosovittimia ei havaittu",
  u8"Aucun adaptateur réseau détecté",
  u8"Keine Netzwerkadapter erkannt",
  u8"Δεν εντοπίστηκαν προσαρμογείς δικτύου",
  u8"Nem észlelhető hálózati adapter",
  u8"Nessun adattatore di rete rilevato",
  u8"ネットワークアダプターが検出されませんでした",
  u8"네트워크 어댑터가 감지되지 않았습니다",
  u8"Ingen nettverksadaptere oppdaget",
  u8"Nie wykryto adapterów sieciowych",
  u8"Nenhum adaptador de rede detectado",
  u8"Nenhum adaptador de rede detectado",
  u8"Nu s-au detectat adaptoare de rețea",
  u8"Сетевые адаптеры не обнаружены",
  u8"No se detectaron adaptadores de red",
  u8"No se detectaron adaptadores de red",
  u8"Inga nätverksadaptrar hittades",
  u8"ไม่พบอะแดปเตอร์เครือข่าย",
  u8"Ağ bağdaştırıcısı algılanmadı",
  u8"Мережеві адаптери не виявлено",
  u8"Không phát hiện bộ điều hợp mạng",
  u8"Nije otkriven nijedan mrežni adapter",
  u8"Tidak ada adaptor jaringan terdeteksi",
  u8"Tiada penyesuai rangkaian dikesan",
};

const char translationRetry[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Retry",
  u8"إعادة المحاولة",
  u8"Опит отново",
  u8"重试",
  u8"重試",
  u8"Zkusit znovu",
  u8"Prøv igen",
  u8"Opnieuw proberen",
  u8"Yritä uudelleen",
  u8"Réessayer",
  u8"Erneut versuchen",
  u8"Επανάληψη",
  u8"Újrapróbálás",
  u8"Riprova",
  u8"再試行",
  u8"다시 시도",
  u8"Prøv igjen",
  u8"Ponów",
  u8"Tentar novamente",
  u8"Tentar novamente",
  u8"Reîncearcă",
  u8"Повторить",
  u8"Reintentar",
  u8"Reintentar",
  u8"Försök igen",
  u8"ลองอีกครั้ง",
  u8"Yeniden Dene",
  u8"Повторити",
  u8"Thử lại",
  u8"Pokušaj ponovno",
  u8"Coba lagi",
  u8"Cuba semula",
};

const char translationBridgeNotConnected[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"GSE bridge not connected. Is the emu loaded?",
  u8"جسر GSE غير متصل. هل تم تحميل المحاكي؟",
  u8"Мостът GSE не е свързан. Зареден ли е емулаторът?",
  u8"GSE 桥接未连接。模拟器已加载吗？",
  u8"GSE 橋接未連線。模擬器已載入嗎？",
  u8"Most GSE není připojen. Je emulátor načten?",
  u8"GSE-bro ikke forbundet. Er emulatoren indlæst?",
  u8"GSE-brug niet verbonden. Is de emulator geladen?",
  u8"GSE-siltaa ei ole yhdistetty. Onko emulaattori ladattu?",
  u8"Passerelle GSE non connectée. L’émulateur est-il chargé ?",
  u8"GSE-Brücke nicht verbunden. Ist der Emulator geladen?",
  u8"Η γέφυρα GSE δεν είναι συνδεδεμένη. Έχει φορτωθεί ο εξομοιωτής;",
  u8"A GSE híd nincs csatlakoztatva. Betöltődött az emulátor?",
  u8"Bridge GSE non connessa. L’emulatore è caricato?",
  u8"GSEブリッジが接続されていません。エミュレーターは読み込まれていますか？",
  u8"GSE 브리지가 연결되지 않았습니다. 에뮬레이터가 로드되었나요?",
  u8"GSE-broen er ikke tilkoblet. Er emulatoren lastet?",
  u8"Most GSE nie jest połączony. Czy emulator jest załadowany?",
  u8"Bridge GSE não ligado. O emulador está carregado?",
  u8"Bridge GSE não conectado. O emulador está carregado?",
  u8"Puntea GSE nu este conectată. Este emulatorul încărcat?",
  u8"Мост GSE не подключён. Эмулятор загружен?",
  u8"Puente GSE no conectado. ¿Está cargado el emulador?",
  u8"Puente GSE no conectado. ¿Está cargado el emulador?",
  u8"GSE-bryggan är inte ansluten. Är emulatorn laddad?",
  u8"บริดจ์ GSE ไม่ได้เชื่อมต่อ อีมูเลเตอร์โหลดแล้วหรือยัง?",
  u8"GSE köprüsü bağlı değil. Emülatör yüklü mü?",
  u8"Міст GSE не підключено. Чи завантажено емулятор?",
  u8"Cầu GSE chưa được kết nối. Trình giả lập đã được tải chưa?",
  u8"GSE most nije povezan. Je li emulator učitan?",
  u8"Jembatan GSE tidak terhubung. Apakah emulator sudah dimuat?",
  u8"Jambatan GSE tidak bersambung. Adakah emulator dimuatkan?",
};

const char translationOverlayVersionFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  应用 %u  |  %s",
  u8"GSE Overlay v%u  |  應用程式 %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  Приложение %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  Uygulama %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
  u8"GSE Overlay v%u  |  App %u  |  %s",
};

const char translationAchievement[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Achievement",
  u8"إنجاز",
  u8"Постижение",
  u8"成就",
  u8"成就",
  u8"Úspěch",
  u8"Præstation",
  u8"Prestatie",
  u8"Saavutus",
  u8"Succès",
  u8"Erfolg",
  u8"Επίτευγμα",
  u8"Teljesítmény",
  u8"Obiettivo",
  u8"実績",
  u8"업적",
  u8"Prestasjon",
  u8"Osiągnięcie",
  u8"Conquista",
  u8"Conquista",
  u8"Realizare",
  u8"Достижение",
  u8"Logro",
  u8"Logro",
  u8"Prestation",
  u8"ความสำเร็จ",
  u8"Başarım",
  u8"Досягнення",
  u8"Thành tựu",
  u8"Postignuće",
  u8"Pencapaian",
  u8"Pencapaian",
};

const char translationInProgress[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"In Progress",
  u8"قيد التقدم",
  u8"В процес",
  u8"进行中",
  u8"進行中",
  u8"Probíhá",
  u8"I gang",
  u8"In uitvoering",
  u8"Kesken",
  u8"En cours",
  u8"In Bearbeitung",
  u8"Σε εξέλιξη",
  u8"Folyamatban",
  u8"In corso",
  u8"進行中",
  u8"진행 중",
  u8"Pågår",
  u8"W toku",
  u8"Em andamento",
  u8"Em andamento",
  u8"În curs",
  u8"В процессе",
  u8"En progreso",
  u8"En progreso",
  u8"Pågående",
  u8"กำลังดำเนินการ",
  u8"Devam Ediyor",
  u8"Виконується",
  u8"Đang thực hiện",
  u8"U tijeku",
  u8"Sedang berlangsung",
  u8"Sedang Dicapai",
};

const char translationMyAchievements[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"My Achievements",
  u8"إنجازاتي",
  u8"Моите постижения",
  u8"我的成就",
  u8"我的成就",
  u8"Moje úspěchy",
  u8"Mine præstationer",
  u8"Mijn prestaties",
  u8"Omat saavutukset",
  u8"Mes succès",
  u8"Meine Erfolge",
  u8"Τα επιτεύγματά μου",
  u8"Saját teljesítmények",
  u8"I miei obiettivi",
  u8"自分の実績",
  u8"내 업적",
  u8"Mine prestasjoner",
  u8"Moje osiągnięcia",
  u8"Minhas conquistas",
  u8"Minhas conquistas",
  u8"Realizările mele",
  u8"Мои достижения",
  u8"Mis logros",
  u8"Mis logros",
  u8"Mina prestationer",
  u8"ความสำเร็จของฉัน",
  u8"Başarımlarım",
  u8"Мої досягнення",
  u8"Thành tựu của tôi",
  u8"Moja postignuća",
  u8"Pencapaian saya",
  u8"Pencapaian Saya",
};

const char translationGroups[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Groups",
  u8"المجموعات",
  u8"Групи",
  u8"分组",
  u8"群組",
  u8"Skupiny",
  u8"Grupper",
  u8"Groepen",
  u8"Ryhmät",
  u8"Groupes",
  u8"Gruppen",
  u8"Ομάδες",
  u8"Csoportok",
  u8"Gruppi",
  u8"グループ",
  u8"그룹",
  u8"Grupper",
  u8"Grupy",
  u8"Grupos",
  u8"Grupos",
  u8"Grupuri",
  u8"Группы",
  u8"Grupos",
  u8"Grupos",
  u8"Grupper",
  u8"กลุ่ม",
  u8"Gruplar",
  u8"Групи",
  u8"Nhóm",
  u8"Grupe",
  u8"Grup",
  u8"Kumpulan",
};

const char translationGlobalStats[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Global Stats",
  u8"الإحصاءات العامة",
  u8"Глобални статистики",
  u8"全球统计",
  u8"全球統計",
  u8"Globální statistiky",
  u8"Globale statistikker",
  u8"Globale statistieken",
  u8"Globaalit tilastot",
  u8"Statistiques globales",
  u8"Globale Statistiken",
  u8"Καθολικά στατιστικά",
  u8"Globális statisztikák",
  u8"Statistiche globali",
  u8"グローバル統計",
  u8"전역 통계",
  u8"Global statistikk",
  u8"Statystyki globalne",
  u8"Estatísticas globais",
  u8"Estatísticas globais",
  u8"Statistici globale",
  u8"Глобальная статистика",
  u8"Estadísticas globales",
  u8"Estadísticas globales",
  u8"Global statistik",
  u8"สถิติทั้งหมด",
  u8"Küresel İstatistikler",
  u8"Глобальна статистика",
  u8"Thống kê toàn cục",
  u8"Globalna statistika",
  u8"Statistik global",
  u8"Statistik Global",
};

const char translationAchievementFlagMissable[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"[Missable]",
  u8"[قابل للفوْت]",
  u8"[Пропустимо]",
  u8"[可错过]",
  u8"[可錯過]",
  u8"[Propásnutelné]",
  u8"[Kan misses]",
  u8"[Misbaar]",
  u8"[Ohitettava]",
  u8"[Manquable]",
  u8"[Verpassbar]",
  u8"[Παραλείψιμο]",
  u8"[Kihagyható]",
  u8"[Perdibile]",
  u8"[取り逃し可能]",
  u8"[놓칠 수 있음]",
  u8"[Kan misses]",
  u8"[Możliwe do pominięcia]",
  u8"[Perdível]",
  u8"[Perdível]",
  u8"[Ratisabil]",
  u8"[Пропускаемое]",
  u8"[Perdible]",
  u8"[Perdible]",
  u8"[Kan missas]",
  u8"[อาจพลาดได้]",
  u8"[Kaçırılabilir]",
  u8"[Пропускне]",
  u8"[Có thể bỏ lỡ]",
  u8"[Može se propustiti]",
  u8"[Dapat terlewat]",
  u8"[Boleh Terlepas]",
};

const char translationAchievementFlagBugged[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"[Bugged]",
  u8"[معطل]",
  u8"[Бъгово]",
  u8"[有错误]",
  u8"[有錯誤]",
  u8"[Chybné]",
  u8"[Fejlbehæftet]",
  u8"[Bug]",
  u8"[Viallinen]",
  u8"[Bugué]",
  u8"[Fehlerhaft]",
  u8"[Με σφάλμα]",
  u8"[Hibás]",
  u8"[Bug]",
  u8"[バグあり]",
  u8"[버그 있음]",
  u8"[Feil]",
  u8"[Z błędem]",
  u8"[Com bug]",
  u8"[Com bug]",
  u8"[Cu erori]",
  u8"[С ошибкой]",
  u8"[Con error]",
  u8"[Con error]",
  u8"[Buggy]",
  u8"[มีบั๊ก]",
  u8"[Hatalı]",
  u8"[З помилкою]",
  u8"[Lỗi]",
  u8"[S greškom]",
  u8"[Bermasalah]",
  u8"[Rosak]",
};

const char translationAchievementFlagOnlineOnly[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"[Online Only]",
  u8"[عبر الإنترنت فقط]",
  u8"[Само онлайн]",
  u8"[仅限在线]",
  u8"[僅限線上]",
  u8"[Pouze online]",
  u8"[Kun online]",
  u8"[Alleen online]",
  u8"[Vain verkossa]",
  u8"[En ligne uniquement]",
  u8"[Nur Online]",
  u8"[Μόνο σε σύνδεση]",
  u8"[Csak online]",
  u8"[Solo online]",
  u8"[オンライン専用]",
  u8"[온라인 전용]",
  u8"[Kun på nett]",
  u8"[Tylko online]",
  u8"[Somente online]",
  u8"[Somente online]",
  u8"[Doar online]",
  u8"[Только онлайн]",
  u8"[Solo en línea]",
  u8"[Solo en línea]",
  u8"[Endast online]",
  u8"[ออนไลน์เท่านั้น]",
  u8"[Yalnızca Çevrimiçi]",
  u8"[Лише онлайн]",
  u8"[Chỉ trực tuyến]",
  u8"[Samo online]",
  u8"[Hanya daring]",
  u8"[Dalam Talian Sahaja]",
};

const char translationAchievementFlagSpecial[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"[Special]",
  u8"[خاص]",
  u8"[Специално]",
  u8"[特殊]",
  u8"[特殊]",
  u8"[Speciální]",
  u8"[Speciel]",
  u8"[Speciaal]",
  u8"[Erityinen]",
  u8"[Spécial]",
  u8"[Speziell]",
  u8"[Ειδικό]",
  u8"[Különleges]",
  u8"[Speciale]",
  u8"[スペシャル]",
  u8"[특별]",
  u8"[Spesiell]",
  u8"[Specjalne]",
  u8"[Especial]",
  u8"[Especial]",
  u8"[Special]",
  u8"[Особое]",
  u8"[Especial]",
  u8"[Especial]",
  u8"[Speciell]",
  u8"[พิเศษ]",
  u8"[Özel]",
  u8"[Особливе]",
  u8"[Đặc biệt]",
  u8"[Posebno]",
  u8"[Khusus]",
  u8"[Khas]",
};

const char translationHuntersPercentFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"| %.1f%% of hunters",
  u8"| %.1f%% من اللاعبين",
  u8"| %.1f%% играчи",
  u8"| %.1f%% 的玩家",
  u8"| %.1f%% 的玩家",
  u8"| %.1f%% hráčů",
  u8"| %.1f%% af spillere",
  u8"| %.1f%% van spelers",
  u8"| %.1f%% pelaajista",
  u8"| %.1f%% des joueurs",
  u8"| %.1f%% der Spieler",
  u8"| %.1f%% παίκτες",
  u8"| %.1f%% játékos",
  u8"| %.1f%% dei giocatori",
  u8"| プレイヤーの %.1f%%",
  u8"| 플레이어 %.1f%%",
  u8"| %.1f%% av spillere",
  u8"| %.1f%% graczy",
  u8"| %.1f%% dos jogadores",
  u8"| %.1f%% dos jogadores",
  u8"| %.1f%% dintre jucători",
  u8"| %.1f%% игроков",
  u8"| %.1f%% de los jugadores",
  u8"| %.1f%% de los jugadores",
  u8"| %.1f%% av spelare",
  u8"| %.1f%% ของผู้เล่น",
  u8"| %.1f%% oyuncu",
  u8"| %.1f%% гравців",
  u8"| %.1f%% người chơi",
  u8"| %.1f%% igrača",
  u8"| %.1f%% pemain",
  u8"| %.1f%% pemburu",
};

const char translationGroupAssignmentsDiffer[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"group assignments differ",
  u8"تعيينات المجموعات مختلفة",
  u8"разпределенията на групите се различават",
  u8"分组分配不同",
  u8"分組分配不同",
  u8"přiřazení skupin se liší",
  u8"gruppetildelinger er forskellige",
  u8"groepsindelingen verschillen",
  u8"ryhmämääritykset eroavat",
  u8"les affectations de groupe diffèrent",
  u8"Gruppenzuordnungen unterscheiden sich",
  u8"οι αντιστοιχίσεις ομάδων διαφέρουν",
  u8"a csoport-hozzárendelések eltérnek",
  u8"le assegnazioni dei gruppi differiscono",
  u8"グループの割り当てが異なります",
  u8"그룹 할당이 다릅니다",
  u8"gruppetildelinger er forskjellige",
  u8"przypisania grup się różnią",
  u8"as atribuições de grupo diferem",
  u8"as atribuições de grupo diferem",
  u8"atribuirile grupurilor diferă",
  u8"назначения групп отличаются",
  u8"las asignaciones de grupo difieren",
  u8"las asignaciones de grupo difieren",
  u8"grupptilldelningar skiljer sig",
  u8"การกำหนดกลุ่มแตกต่างกัน",
  u8"grup atamaları farklı",
  u8"призначення груп відрізняються",
  u8"phân công nhóm khác nhau",
  u8"dodjele grupa se razlikuju",
  u8"penetapan grup berbeda",
  u8"penetapan kumpulan berbeza",
};

const char translationNoAchievementsActive[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"No achievements with active progress.",
  u8"لا توجد إنجازات بتقدم نشط.",
  u8"Няма постижения с активен напредък.",
  u8"没有正在进行的成就进度。",
  u8"沒有進行中的成就進度。",
  u8"Žádné úspěchy s aktivním pokrokem.",
  u8"Ingen præstationer med aktiv fremgang.",
  u8"Geen prestaties met actieve voortgang.",
  u8"Ei saavutuksia, joilla on aktiivista edistymistä.",
  u8"Aucun succès avec une progression active.",
  u8"Keine Erfolge mit aktivem Fortschritt.",
  u8"Δεν υπάρχουν επιτεύγματα με ενεργή πρόοδο.",
  u8"Nincs aktív haladással rendelkező teljesítmény.",
  u8"Nessun obiettivo con progresso attivo.",
  u8"進行中の実績はありません。",
  u8"진행 중인 업적이 없습니다.",
  u8"Ingen prestasjoner med aktiv fremdrift.",
  u8"Brak osiągnięć z aktywnym postępem.",
  u8"Nenhuma conquista com progresso ativo.",
  u8"Nenhuma conquista com progresso ativo.",
  u8"Nicio realizare cu progres activ.",
  u8"Нет достижений с активным прогрессом.",
  u8"No hay logros con progreso activo.",
  u8"No hay logros con progreso activo.",
  u8"Inga prestationer med aktivt framsteg.",
  u8"ไม่มีความสำเร็จที่มีความคืบหน้าอยู่",
  u8"Etkin ilerlemesi olan başarım yok.",
  u8"Немає досягнень з активним прогресом.",
  u8"Không có thành tựu nào đang tiến hành.",
  u8"Nema postignuća s aktivnim napretkom.",
  u8"Tidak ada pencapaian dengan kemajuan aktif.",
  u8"Tiada pencapaian dengan kemajuan aktif.",
};

const char translationNoAchievementsSearch[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"No achievements match your search.",
  u8"لا يوجد إنجاز يطابق البحث.",
  u8"Няма постижения, отговарящи на търсенето.",
  u8"没有符合搜索条件的成就。",
  u8"沒有符合搜尋條件的成就。",
  u8"Žádné úspěchy neodpovídají vyhledávání.",
  u8"Ingen præstationer matcher din søgning.",
  u8"Geen prestaties komen overeen met je zoekopdracht.",
  u8"Hakua vastaavia saavutuksia ei löytynyt.",
  u8"Aucun succès ne correspond à votre recherche.",
  u8"Keine Erfolge entsprechen deiner Suche.",
  u8"Κανένα επίτευγμα δεν ταιριάζει με την αναζήτηση.",
  u8"Egyetlen teljesítmény sem felel meg a keresésnek.",
  u8"Nessun obiettivo corrisponde alla ricerca.",
  u8"検索に一致する実績はありません。",
  u8"검색과 일치하는 업적이 없습니다.",
  u8"Ingen prestasjoner samsvarer med søket.",
  u8"Brak osiągnięć pasujących do wyszukiwania.",
  u8"Nenhuma conquista corresponde à sua busca.",
  u8"Nenhuma conquista corresponde à sua busca.",
  u8"Nicio realizare nu corespunde căutării.",
  u8"Нет достижений, соответствующих запросу.",
  u8"Ningún logro coincide con tu búsqueda.",
  u8"Ningún logro coincide con tu búsqueda.",
  u8"Inga prestationer matchar din sökning.",
  u8"ไม่มีความสำเร็จที่ตรงกับการค้นหา",
  u8"Aramanızla eşleşen başarım yok.",
  u8"Жодне досягнення не відповідає пошуку.",
  u8"Không có thành tựu nào khớp với tìm kiếm.",
  u8"Nijedno postignuće ne odgovara pretrazi.",
  u8"Tidak ada pencapaian yang cocok dengan pencarian.",
  u8"Tiada pencapaian sepadan dengan carian anda.",
};

const char translationReset[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Reset",
  u8"إعادة تعيين",
  u8"Нулиране",
  u8"重置",
  u8"重設",
  u8"Obnovit",
  u8"Nulstil",
  u8"Resetten",
  u8"Nollaa",
  u8"Réinitialiser",
  u8"Zurücksetzen",
  u8"Επαναφορά",
  u8"Visszaállítás",
  u8"Reimposta",
  u8"リセット",
  u8"초기화",
  u8"Tilbakestill",
  u8"Resetuj",
  u8"Redefinir",
  u8"Redefinir",
  u8"Resetează",
  u8"Сбросить",
  u8"Restablecer",
  u8"Restablecer",
  u8"Återställ",
  u8"รีเซ็ต",
  u8"Sıfırla",
  u8"Скинути",
  u8"Đặt lại",
  u8"Ponovno postavi",
  u8"Atur ulang",
  u8"Tetapkan semula",
};

const char translationSimulate[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Simulate",
  u8"محاكاة",
  u8"Симулиране",
  u8"模拟",
  u8"模擬",
  u8"Simulovat",
  u8"Simuler",
  u8"Simuleren",
  u8"Simuloi",
  u8"Simuler",
  u8"Simulieren",
  u8"Προσομοίωση",
  u8"Szimulálás",
  u8"Simula",
  u8"シミュレート",
  u8"시뮬레이션",
  u8"Simuler",
  u8"Symuluj",
  u8"Simular",
  u8"Simular",
  u8"Simulează",
  u8"Симулировать",
  u8"Simular",
  u8"Simular",
  u8"Simulera",
  u8"จำลอง",
  u8"Simüle Et",
  u8"Симулювати",
  u8"Mô phỏng",
  u8"Simuliraj",
  u8"Simulasikan",
  u8"Simulasi",
};

const char translationAchievementNotifications[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Achievement notifications",
  u8"إشعارات الإنجازات",
  u8"Известия за постижения",
  u8"成就通知",
  u8"成就通知",
  u8"Oznámení úspěchů",
  u8"Præstationsnotifikationer",
  u8"Prestatiemeldingen",
  u8"Saavutusilmoitukset",
  u8"Notifications de succès",
  u8"Erfolgsbenachrichtigungen",
  u8"Ειδοποιήσεις επιτευγμάτων",
  u8"Teljesítményértesítések",
  u8"Notifiche obiettivi",
  u8"実績通知",
  u8"업적 알림",
  u8"Prestasjonsvarsler",
  u8"Powiadomienia o osiągnięciach",
  u8"Notificações de conquistas",
  u8"Notificações de conquistas",
  u8"Notificări realizări",
  u8"Уведомления о достижениях",
  u8"Notificaciones de logros",
  u8"Notificaciones de logros",
  u8"Prestationsaviseringar",
  u8"การแจ้งเตือนความสำเร็จ",
  u8"Başarım bildirimleri",
  u8"Сповіщення про досягнення",
  u8"Thông báo thành tựu",
  u8"Obavijesti o postignućima",
  u8"Notifikasi pencapaian",
  u8"Pemberitahuan pencapaian",
};

const char translationAchievementProgressNotifications[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Achievement progress notifications",
  u8"إشعارات تقدم الإنجازات",
  u8"Известия за напредък на постижения",
  u8"成就进度通知",
  u8"成就進度通知",
  u8"Oznámení pokroku úspěchů",
  u8"Notifikationer om præstationsfremgang",
  u8"Voortgangsmeldingen voor prestaties",
  u8"Saavutusedistymisilmoitukset",
  u8"Notifications de progression des succès",
  u8"Erfolgsfortschritts-Benachrichtigungen",
  u8"Ειδοποιήσεις προόδου επιτευγμάτων",
  u8"Teljesítményhaladás-értesítések",
  u8"Notifiche progresso obiettivi",
  u8"実績進行通知",
  u8"업적 진행 알림",
  u8"Varsler om prestasjonsfremdrift",
  u8"Powiadomienia o postępie osiągnięć",
  u8"Notificações de progresso de conquistas",
  u8"Notificações de progresso de conquistas",
  u8"Notificări progres realizări",
  u8"Уведомления о прогрессе достижений",
  u8"Notificaciones de progreso de logros",
  u8"Notificaciones de progreso de logros",
  u8"Aviseringar om prestationsframsteg",
  u8"การแจ้งเตือนความคืบหน้าความสำเร็จ",
  u8"Başarım ilerleme bildirimleri",
  u8"Сповіщення про прогрес досягнень",
  u8"Thông báo tiến độ thành tựu",
  u8"Obavijesti o napretku postignuća",
  u8"Notifikasi kemajuan pencapaian",
  u8"Pemberitahuan kemajuan pencapaian",
};

const char translationAchievementProgress[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Achievement progress",
  u8"تقدم الإنجازات",
  u8"Напредък на постижения",
  u8"成就进度",
  u8"成就進度",
  u8"Pokrok úspěchů",
  u8"Præstationsfremgang",
  u8"Prestatievoortgang",
  u8"Saavutusedistyminen",
  u8"Progression des succès",
  u8"Erfolgsfortschritt",
  u8"Πρόοδος επιτευγμάτων",
  u8"Teljesítmény haladása",
  u8"Progresso obiettivi",
  u8"実績の進行",
  u8"업적 진행",
  u8"Prestasjonsfremdrift",
  u8"Postęp osiągnięć",
  u8"Progresso de conquistas",
  u8"Progresso de conquistas",
  u8"Progres realizări",
  u8"Прогресс достижений",
  u8"Progreso de logros",
  u8"Progreso de logros",
  u8"Prestationsframsteg",
  u8"ความคืบหน้าความสำเร็จ",
  u8"Başarım ilerlemesi",
  u8"Прогрес досягнень",
  u8"Tiến độ thành tựu",
  u8"Napredak postignuća",
  u8"Kemajuan pencapaian",
  u8"Kemajuan pencapaian",
};

const char translationFriendNotifications[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Friend notifications",
  u8"إشعارات الأصدقاء",
  u8"Известия за приятели",
  u8"好友通知",
  u8"好友通知",
  u8"Oznámení přátel",
  u8"Vennenotifikationer",
  u8"Vriendenmeldingen",
  u8"Kaveri-ilmoitukset",
  u8"Notifications d’amis",
  u8"Freundesbenachrichtigungen",
  u8"Ειδοποιήσεις φίλων",
  u8"Barátértesítések",
  u8"Notifiche amici",
  u8"フレンド通知",
  u8"친구 알림",
  u8"Venner-varsler",
  u8"Powiadomienia o znajomych",
  u8"Notificações de amigos",
  u8"Notificações de amigos",
  u8"Notificări prieteni",
  u8"Уведомления о друзьях",
  u8"Notificaciones de amigos",
  u8"Notificaciones de amigos",
  u8"Vänaviseringar",
  u8"การแจ้งเตือนเพื่อน",
  u8"Arkadaş bildirimleri",
  u8"Сповіщення про друзів",
  u8"Thông báo bạn bè",
  u8"Obavijesti o prijateljima",
  u8"Notifikasi teman",
  u8"Pemberitahuan rakan",
};

const char translationDisableAllWarnings[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Disable all warnings",
  u8"تعطيل جميع التحذيرات",
  u8"Деактивиране на всички предупреждения",
  u8"禁用所有警告",
  u8"停用所有警告",
  u8"Vypnout všechna varování",
  u8"Deaktiver alle advarsler",
  u8"Alle waarschuwingen uitschakelen",
  u8"Poista kaikki varoitukset käytöstä",
  u8"Désactiver tous les avertissements",
  u8"Alle Warnungen deaktivieren",
  u8"Απενεργοποίηση όλων των προειδοποιήσεων",
  u8"Minden figyelmeztetés kikapcsolása",
  u8"Disattiva tutti gli avvisi",
  u8"すべての警告を無効にする",
  u8"모든 경고 비활성화",
  u8"Deaktiver alle advarsler",
  u8"Wyłącz wszystkie ostrzeżenia",
  u8"Desativar todos os avisos",
  u8"Desativar todos os avisos",
  u8"Dezactivează toate avertismentele",
  u8"Отключить все предупреждения",
  u8"Desactivar todas las advertencias",
  u8"Desactivar todas las advertencias",
  u8"Inaktivera alla varningar",
  u8"ปิดใช้งานคำเตือนทั้งหมด",
  u8"Tüm uyarıları devre dışı bırak",
  u8"Вимкнути всі попередження",
  u8"Tắt tất cả cảnh báo",
  u8"Onemogući sva upozorenja",
  u8"Nonaktifkan semua peringatan",
  u8"Lumpuhkan semua amaran",
};

const char translationDisableBadAppIdWarning[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Disable bad AppID warning",
  u8"تعطيل تحذير AppID الخاطئ",
  u8"Деактивиране на предупреждението за грешен AppID",
  u8"禁用错误 AppID 警告",
  u8"停用錯誤 AppID 警告",
  u8"Vypnout varování na špatné AppID",
  u8"Deaktiver advarsel om forkert AppID",
  u8"Waarschuwing voor verkeerde AppID uitschakelen",
  u8"Poista väärän AppID:n varoitus käytöstä",
  u8"Désactiver l’avertissement de mauvais AppID",
  u8"Warnung bei falscher AppID deaktivieren",
  u8"Απενεργοποίηση προειδοποίησης λάθος AppID",
  u8"Hibás AppID figyelmeztetés kikapcsolása",
  u8"Disattiva avviso AppID errato",
  u8"不正なAppIDの警告を無効にする",
  u8"잘못된 AppID 경고 비활성화",
  u8"Deaktiver advarsel om feil AppID",
  u8"Wyłącz ostrzeżenie o błędnym AppID",
  u8"Desativar aviso de AppID inválido",
  u8"Desativar aviso de AppID inválido",
  u8"Dezactivează avertismentul AppID greșit",
  u8"Отключить предупреждение о неверном AppID",
  u8"Desactivar advertencia de AppID incorrecto",
  u8"Desactivar advertencia de AppID incorrecto",
  u8"Inaktivera varning om felaktigt AppID",
  u8"ปิดใช้งานคำเตือน AppID ผิด",
  u8"Hatalı AppID uyarısını devre dışı bırak",
  u8"Вимкнути попередження про неправильний AppID",
  u8"Tắt cảnh báo AppID sai",
  u8"Onemogući upozorenje o pogrešnom AppID-u",
  u8"Nonaktifkan peringatan AppID salah",
  u8"Lumpuhkan amaran AppID tidak sah",
};

const char translationDisableLocalSaveWarning[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Disable local save warning",
  u8"تعطيل تحذير الحفظ المحلي",
  u8"Деактивиране на предупреждението за локално запазване",
  u8"禁用本地保存警告",
  u8"停用本機儲存警告",
  u8"Vypnout varování o místním ukládání",
  u8"Deaktiver advarsel om lokal gemning",
  u8"Waarschuwing voor lokaal opslaan uitschakelen",
  u8"Poista paikallisen tallennuksen varoitus käytöstä",
  u8"Désactiver l’avertissement de sauvegarde locale",
  u8"Warnung bei lokalem Speichern deaktivieren",
  u8"Απενεργοποίηση προειδοποίησης τοπικής αποθήκευσης",
  u8"Helyi mentési figyelmeztetés kikapcsolása",
  u8"Disattiva avviso salvataggio locale",
  u8"ローカル保存の警告を無効にする",
  u8"로컬 저장 경고 비활성화",
  u8"Deaktiver advarsel om lokal lagring",
  u8"Wyłącz ostrzeżenie o lokalnym zapisie",
  u8"Desativar aviso de guardadamento local",
  u8"Desativar aviso de salvamento local",
  u8"Dezactivează avertismentul de salvare locală",
  u8"Отключить предупреждение о локальном сохранении",
  u8"Desactivar advertencia de guardado local",
  u8"Desactivar advertencia de guardado local",
  u8"Inaktivera varning om lokal sparning",
  u8"ปิดใช้งานคำเตือนการบันทึกในเครื่อง",
  u8"Yerel kayıt uyarısını devre dışı bırak",
  u8"Вимкнути попередження про локальне збереження",
  u8"Tắt cảnh báo lưu cục bộ",
  u8"Onemogući upozorenje o lokalnom spremanju",
  u8"Nonaktifkan peringatan simpan lokal",
  u8"Lumpuhkan amaran simpanan setempat",
};

const char translationNotifications[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Notifications",
  u8"الإشعارات",
  u8"Известия",
  u8"通知",
  u8"通知",
  u8"Oznámení",
  u8"Notifikationer",
  u8"Meldingen",
  u8"Ilmoitukset",
  u8"Notifications",
  u8"Benachrichtigungen",
  u8"Ειδοποιήσεις",
  u8"Értesítések",
  u8"Notifiche",
  u8"通知",
  u8"알림",
  u8"Varsler",
  u8"Powiadomienia",
  u8"Notificações",
  u8"Notificações",
  u8"Notificări",
  u8"Уведомления",
  u8"Notificaciones",
  u8"Notificaciones",
  u8"Aviseringar",
  u8"การแจ้งเตือน",
  u8"Bildirimler",
  u8"Сповіщення",
  u8"Thông báo",
  u8"Obavijesti",
  u8"Notifikasi",
  u8"Pemberitahuan",
};

const char translationWarnings[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Warnings",
  u8"التحذيرات",
  u8"Предупреждения",
  u8"警告",
  u8"警告",
  u8"Varování",
  u8"Advarsler",
  u8"Waarschuwingen",
  u8"Varoitukset",
  u8"Avertissements",
  u8"Warnungen",
  u8"Προειδοποιήσεις",
  u8"Figyelmeztetések",
  u8"Avvisi",
  u8"警告",
  u8"경고",
  u8"Advarsler",
  u8"Ostrzeżenia",
  u8"Avisos",
  u8"Avisos",
  u8"Avertismente",
  u8"Предупреждения",
  u8"Advertencias",
  u8"Advertencias",
  u8"Varningar",
  u8"คำเตือน",
  u8"Uyarılar",
  u8"Попередження",
  u8"Cảnh báo",
  u8"Upozorenja",
  u8"Peringatan",
  u8"Amaran",
};

const char translationWarningBanner[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"WARNING WARNING WARNING",
  u8"تحذير تحذير تحذير",
  u8"ПРЕДУПРЕЖДЕНИЕ ПРЕДУПРЕЖДЕНИЕ ПРЕДУПРЕЖДЕНИЕ",
  u8"警告 警告 警告",
  u8"警告 警告 警告",
  u8"VAROVÁNÍ VAROVÁNÍ VAROVÁNÍ",
  u8"ADVARSEL ADVARSEL ADVARSEL",
  u8"WAARSCHUWING WAARSCHUWING WAARSCHUWING",
  u8"VAROITUS VAROITUS VAROITUS",
  u8"AVERTISSEMENT AVERTISSEMENT AVERTISSEMENT",
  u8"WARNUNG WARNUNG WARNUNG",
  u8"ΠΡΟΕΙΔΟΠΟΙΗΣΗ ΠΡΟΕΙΔΟΠΟΙΗΣΗ ΠΡΟΕΙΔΟΠΟΙΗΣΗ",
  u8"FIGYELMEZTETÉS FIGYELMEZTETÉS FIGYELMEZTETÉS",
  u8"AVVISO AVVISO AVVISO",
  u8"警告 警告 警告",
  u8"경고 경고 경고",
  u8"ADVARSEL ADVARSEL ADVARSEL",
  u8"OSTRZEŻENIE OSTRZEŻENIE OSTRZEŻENIE",
  u8"AVISO AVISO AVISO",
  u8"AVISO AVISO AVISO",
  u8"AVERTISMENT AVERTISMENT AVERTISMENT",
  u8"ПРЕДУПРЕЖДЕНИЕ ПРЕДУПРЕЖДЕНИЕ ПРЕДУПРЕЖДЕНИЕ",
  u8"ADVERTENCIA ADVERTENCIA ADVERTENCIA",
  u8"ADVERTENCIA ADVERTENCIA ADVERTENCIA",
  u8"VARNING VARNING VARNING",
  u8"คำเตือน คำเตือน คำเตือน",
  u8"UYARI UYARI UYARI",
  u8"ПОПЕРЕДЖЕННЯ ПОПЕРЕДЖЕННЯ ПОПЕРЕДЖЕННЯ",
  u8"CẢNH BÁO CẢNH BÁO CẢNH BÁO",
  u8"UPOZORENJE UPOZORENJE UPOZORENJE",
  u8"PERINGATAN PERINGATAN PERINGATAN",
  u8"AMARAN AMARAN AMARAN",
};

const char translationSceAssets[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"SCE Assets",
  u8"أصول SCE",
  u8"SCE активи",
  u8"SCE 资源",
  u8"SCE 資源",
  u8"SCE obsah",
  u8"SCE-aktiver",
  u8"SCE-assets",
  u8"SCE-sisällöt",
  u8"Ressources SCE",
  u8"SCE-Inhalte",
  u8"SCE πόροι",
  u8"SCE erőforrások",
  u8"Risorse SCE",
  u8"SCEアセット",
  u8"SCE 에셋",
  u8"SCE-ressurser",
  u8"Zasoby SCE",
  u8"Recursos SCE",
  u8"Recursos SCE",
  u8"Resurse SCE",
  u8"Ресурсы SCE",
  u8"Recursos SCE",
  u8"Recursos SCE",
  u8"SCE-tillgångar",
  u8"แอสเซ็ต SCE",
  u8"SCE Varlıkları",
  u8"Ресурси SCE",
  u8"Tài nguyên SCE",
  u8"SCE resursi",
  u8"Aset SCE",
  u8"Aset SCE",
};

const char translationBrowseSceAssets[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Browse SCE Assets",
  u8"تصفح أصول SCE",
  u8"Разглеждане на SCE активите",
  u8"浏览 SCE 资源",
  u8"瀏覽 SCE 資源",
  u8"Procházet SCE obsah",
  u8"Gennemse SCE-aktiver",
  u8"SCE-assets bekijken",
  u8"Selaa SCE-sisältöjä",
  u8"Parcourir les ressources SCE",
  u8"SCE-Inhalte durchsuchen",
  u8"Περιήγηση πόρων SCE",
  u8"SCE erőforrások böngészése",
  u8"Sfoglia risorse SCE",
  u8"SCEアセットを参照",
  u8"SCE 에셋 탐색",
  u8"Bla gjennom SCE-ressurser",
  u8"Przeglądaj zasoby SCE",
  u8"Explorar recursos SCE",
  u8"Explorar recursos SCE",
  u8"Răsfoiește resursele SCE",
  u8"Обзор ресурсов SCE",
  u8"Explorar recursos SCE",
  u8"Explorar recursos SCE",
  u8"Bläddra bland SCE-tillgångar",
  u8"เรียกดูแอสเซ็ต SCE",
  u8"SCE Varlıklarına Göz At",
  u8"Переглянути ресурси SCE",
  u8"Duyệt tài nguyên SCE",
  u8"Pregledaj SCE resurse",
  u8"Jelajahi aset SCE",
  u8"Semak Imbas Aset SCE",
};

const char translationDownloadSceAssets[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Download SCE Assets",
  u8"تنزيل أصول SCE",
  u8"Изтегляне на SCE активите",
  u8"下载 SCE 资源",
  u8"下載 SCE 資源",
  u8"Stáhnout SCE obsah",
  u8"Download SCE-aktiver",
  u8"SCE-assets downloaden",
  u8"Lataa SCE-sisällöt",
  u8"Télécharger les ressources SCE",
  u8"SCE-Inhalte herunterladen",
  u8"Λήψη πόρων SCE",
  u8"SCE erőforrások letöltése",
  u8"Scarica risorse SCE",
  u8"SCEアセットをダウンロード",
  u8"SCE 에셋 다운로드",
  u8"Last ned SCE-ressurser",
  u8"Pobierz zasoby SCE",
  u8"Transferir recursos SCE",
  u8"Baixar recursos SCE",
  u8"Descarcă resursele SCE",
  u8"Загрузить ресурсы SCE",
  u8"Descargar recursos SCE",
  u8"Descargar recursos SCE",
  u8"Ladda ner SCE-tillgångar",
  u8"ดาวน์โหลดแอสเซ็ต SCE",
  u8"SCE Varlıklarını İndir",
  u8"Завантажити ресурси SCE",
  u8"Tải xuống tài nguyên SCE",
  u8"Preuzmi SCE resurse",
  u8"Unduh aset SCE",
  u8"Muat Turun Aset SCE",
};

const char translationDownloadingSceAssets[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Downloading SCE Assets...",
  u8"جارٍ تنزيل أصول SCE...",
  u8"Изтегляне на SCE активите...",
  u8"正在下载 SCE 资源...",
  u8"正在下載 SCE 資源...",
  u8"Stahování SCE obsahu...",
  u8"Downloader SCE-aktiver...",
  u8"SCE-assets downloaden...",
  u8"Ladataan SCE-sisältöjä...",
  u8"Téléchargement des ressources SCE...",
  u8"SCE-Inhalte werden heruntergeladen...",
  u8"Λήψη πόρων SCE...",
  u8"SCE erőforrások letöltése...",
  u8"Download risorse SCE...",
  u8"SCEアセットをダウンロード中...",
  u8"SCE 에셋 다운로드 중...",
  u8"Laster ned SCE-ressurser...",
  u8"Pobieranie zasobów SCE...",
  u8"Transferindo recursos SCE...",
  u8"Baixando recursos SCE...",
  u8"Se descarcă resursele SCE...",
  u8"Загрузка ресурсов SCE...",
  u8"Descargando recursos SCE...",
  u8"Descargando recursos SCE...",
  u8"Laddar ner SCE-tillgångar...",
  u8"กำลังดาวน์โหลดแอสเซ็ต SCE...",
  u8"SCE Varlıkları indiriliyor...",
  u8"Завантаження ресурсів SCE...",
  u8"Đang tải xuống tài nguyên SCE...",
  u8"Preuzimanje SCE resursa...",
  u8"Mengunduh aset SCE...",
  u8"Memuat turun Aset SCE...",
};

const char translationSceAssetsBracket[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"[SCE Assets]",
  u8"[أصول SCE]",
  u8"[SCE активи]",
  u8"[SCE 资源]",
  u8"[SCE 資源]",
  u8"[SCE obsah]",
  u8"[SCE-aktiver]",
  u8"[SCE-assets]",
  u8"[SCE-sisällöt]",
  u8"[Ressources SCE]",
  u8"[SCE-Inhalte]",
  u8"[SCE πόροι]",
  u8"[SCE erőforrások]",
  u8"[Risorse SCE]",
  u8"[SCEアセット]",
  u8"[SCE 에셋]",
  u8"[SCE-ressurser]",
  u8"[Zasoby SCE]",
  u8"[Recursos SCE]",
  u8"[Recursos SCE]",
  u8"[Resurse SCE]",
  u8"[Ресурсы SCE]",
  u8"[Recursos SCE]",
  u8"[Recursos SCE]",
  u8"[SCE-tillgångar]",
  u8"[แอสเซ็ต SCE]",
  u8"[SCE Varlıkları]",
  u8"[Ресурси SCE]",
  u8"[Tài nguyên SCE]",
  u8"[SCE resursi]",
  u8"[Aset SCE]",
  u8"[Aset SCE]",
};

const char translationSceDownloadProgress[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"SCE Download Progress",
  u8"تقدم تنزيل SCE",
  u8"Напредък на изтеглянето на SCE",
  u8"SCE 下载进度",
  u8"SCE 下載進度",
  u8"Průběh stahování SCE",
  u8"SCE-downloadfremgang",
  u8"Voortgang SCE-download",
  u8"SCE-latauksen edistyminen",
  u8"Progression du téléchargement SCE",
  u8"SCE-Download-Fortschritt",
  u8"Πρόοδος λήψης SCE",
  u8"SCE letöltési folyamat",
  u8"Progresso download SCE",
  u8"SCEダウンロードの進行状況",
  u8"SCE 다운로드 진행률",
  u8"SCE-nedlastingsfremdrift",
  u8"Postęp pobierania SCE",
  u8"Progresso do download SCE",
  u8"Progresso do download SCE",
  u8"Progres descărcare SCE",
  u8"Прогресс загрузки SCE",
  u8"Progreso de descarga SCE",
  u8"Progreso de descarga SCE",
  u8"SCE-nedladdningsförlopp",
  u8"ความคืบหน้าการดาวน์โหลด SCE",
  u8"SCE İndirme İlerlemesi",
  u8"Прогрес завантаження SCE",
  u8"Tiến độ tải xuống SCE",
  u8"Napredak preuzimanja SCE",
  u8"Kemajuan unduhan SCE",
  u8"Kemajuan Muat Turun SCE",
};

const char translationAssetsFolderFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Assets folder: %s",
  u8"مجلد الأصول: %s",
  u8"Папка с активи: %s",
  u8"资源文件夹：%s",
  u8"資源資料夾：%s",
  u8"Složka obsahu: %s",
  u8"Aktivmappe: %s",
  u8"Assets-map: %s",
  u8"Sisältökansio: %s",
  u8"Dossier des ressources : %s",
  u8"Inhaltsordner: %s",
  u8"Φάκελος πόρων: %s",
  u8"Erőforrásmappa: %s",
  u8"Cartella risorse: %s",
  u8"アセットフォルダー: %s",
  u8"에셋 폴더: %s",
  u8"Ressursmappe: %s",
  u8"Folder zasobów: %s",
  u8"Pasta de recursos: %s",
  u8"Pasta de recursos: %s",
  u8"Folder resurse: %s",
  u8"Папка ресурсов: %s",
  u8"Carpeta de recursos: %s",
  u8"Carpeta de recursos: %s",
  u8"Tillgångsmapp: %s",
  u8"โฟลเดอร์แอสเซ็ต: %s",
  u8"Varlık klasörü: %s",
  u8"Папка ресурсів: %s",
  u8"Thư mục tài nguyên: %s",
  u8"Mapa resursa: %s",
  u8"Folder aset: %s",
  u8"Folder aset: %s",
};

const char translationAssetsFolderNativeFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Assets folder: GSE Saves/%u/%s",
  u8"مجلد الأصول: GSE Saves/%u/%s",
  u8"Папка с активи: GSE Saves/%u/%s",
  u8"资源文件夹：GSE Saves/%u/%s",
  u8"資源資料夾：GSE Saves/%u/%s",
  u8"Složka obsahu: GSE Saves/%u/%s",
  u8"Aktivmappe: GSE Saves/%u/%s",
  u8"Assets-map: GSE Saves/%u/%s",
  u8"Sisältökansio: GSE Saves/%u/%s",
  u8"Dossier des ressources : GSE Saves/%u/%s",
  u8"Inhaltsordner: GSE Saves/%u/%s",
  u8"Φάκελος πόρων: GSE Saves/%u/%s",
  u8"Erőforrásmappa: GSE Saves/%u/%s",
  u8"Cartella risorse: GSE Saves/%u/%s",
  u8"アセットフォルダー: GSE Saves/%u/%s",
  u8"에셋 폴더: GSE Saves/%u/%s",
  u8"Ressursmappe: GSE Saves/%u/%s",
  u8"Folder zasobów: GSE Saves/%u/%s",
  u8"Pasta de recursos: GSE Saves/%u/%s",
  u8"Pasta de recursos: GSE Saves/%u/%s",
  u8"Folder resurse: GSE Saves/%u/%s",
  u8"Папка ресурсов: GSE Saves/%u/%s",
  u8"Carpeta de recursos: GSE Saves/%u/%s",
  u8"Carpeta de recursos: GSE Saves/%u/%s",
  u8"Tillgångsmapp: GSE Saves/%u/%s",
  u8"โฟลเดอร์แอสเซ็ต: GSE Saves/%u/%s",
  u8"Varlık klasörü: GSE Saves/%u/%s",
  u8"Папка ресурсів: GSE Saves/%u/%s",
  u8"Thư mục tài nguyên: GSE Saves/%u/%s",
  u8"Mapa resursa: GSE Saves/%u/%s",
  u8"Folder aset: GSE Saves/%u/%s",
  u8"Folder aset: GSE Saves/%u/%s",
};

const char translationLvXpFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Lv.%d  %d XP",
  u8"المستوى %d  %d XP",
  u8"Ниво %d  %d XP",
  u8"等级 %d  %d XP",
  u8"等級 %d  %d XP",
  u8"Úr.%d  %d XP",
  u8"Niv.%d  %d XP",
  u8"Niv.%d  %d XP",
  u8"Taso %d  %d XP",
  u8"Niv.%d  %d XP",
  u8"St.%d  %d XP",
  u8"Επίπεδο %d  %d XP",
  u8"Szint.%d  %d XP",
  u8"Liv.%d  %d XP",
  u8"Lv.%d  %d XP",
  u8"Lv.%d  %d XP",
  u8"Niv.%d  %d XP",
  u8"Poz.%d  %d XP",
  u8"Nv.%d  %d XP",
  u8"Nv.%d  %d XP",
  u8"Niv.%d  %d XP",
  u8"Ур.%d  %d XP",
  u8"Nv.%d  %d XP",
  u8"Nv.%d  %d XP",
  u8"Niv.%d  %d XP",
  u8"Lv.%d  %d XP",
  u8"Sv.%d  %d XP",
  u8"Рів.%d  %d XP",
  u8"Lv.%d  %d XP",
  u8"Raz.%d  %d XP",
  u8"Lv.%d  %d XP",
  u8"Lv.%d  %d XP",
};

const char translationLvFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Lv.%d",
  u8"المستوى %d",
  u8"Ниво %d",
  u8"等级 %d",
  u8"等級 %d",
  u8"Úr.%d",
  u8"Niv.%d",
  u8"Niv.%d",
  u8"Taso %d",
  u8"Niv.%d",
  u8"St.%d",
  u8"Επίπεδο %d",
  u8"Szint.%d",
  u8"Liv.%d",
  u8"Lv.%d",
  u8"Lv.%d",
  u8"Niv.%d",
  u8"Poz.%d",
  u8"Nv.%d",
  u8"Nv.%d",
  u8"Niv.%d",
  u8"Ур.%d",
  u8"Nv.%d",
  u8"Nv.%d",
  u8"Niv.%d",
  u8"Lv.%d",
  u8"Sv.%d",
  u8"Рів.%d",
  u8"Lv.%d",
  u8"Raz.%d",
  u8"Lv.%d",
  u8"Lv.%d",
};

const char translationXpFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
  u8"%d XP",
};

const char translationPtsFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Pts: %s",
  u8"النقاط: %s",
  u8"Точки: %s",
  u8"点数：%s",
  u8"點數：%s",
  u8"Body: %s",
  u8"Point: %s",
  u8"Ptn: %s",
  u8"Pist.: %s",
  u8"Pts : %s",
  u8"Pkt.: %s",
  u8"Πόντοι: %s",
  u8"Pont: %s",
  u8"Punti: %s",
  u8"ポイント: %s",
  u8"포인트: %s",
  u8"Poeng: %s",
  u8"Pkt: %s",
  u8"Pts: %s",
  u8"Pts: %s",
  u8"Pct: %s",
  u8"Очки: %s",
  u8"Pts: %s",
  u8"Pts: %s",
  u8"Poäng: %s",
  u8"คะแนน: %s",
  u8"Puan: %s",
  u8"Бали: %s",
  u8"Điểm: %s",
  u8"Bodovi: %s",
  u8"Poin: %s",
  u8"Mata: %s",
};

const char translationDisplayInfo[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Display Info",
  u8"معلومات الشاشة",
  u8"Информация за дисплея",
  u8"显示信息",
  u8"顯示資訊",
  u8"Informace o obrazovce",
  u8"Skærminfo",
  u8"Weergave-info",
  u8"Näyttötiedot",
  u8"Infos d’affichage",
  u8"Anzeigeinformationen",
  u8"Πληροφορίες οθόνης",
  u8"Kijelző információi",
  u8"Informazioni display",
  u8"ディスプレイ情報",
  u8"디스플레이 정보",
  u8"Skjerminfo",
  u8"Informacje o wyświetlaniu",
  u8"Informações da ecrã",
  u8"Informações da tela",
  u8"Info afișaj",
  u8"Сведения о дисплее",
  u8"Información de pantalla",
  u8"Información de pantalla",
  u8"Bildskärmsinformation",
  u8"ข้อมูลจอภาพ",
  u8"Görüntü Bilgisi",
  u8"Інформація про дисплей",
  u8"Thông tin màn hình",
  u8"Informacije o zaslonu",
  u8"Info tampilan",
  u8"Maklumat Paparan",
};

const char translationDisplayFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Display %d: %s",
  u8"الشاشة %d: %s",
  u8"Дисплей %d: %s",
  u8"显示器 %d：%s",
  u8"顯示器 %d：%s",
  u8"Obrazovka %d: %s",
  u8"Skærm %d: %s",
  u8"Weergave %d: %s",
  u8"Näyttö %d: %s",
  u8"Écran %d : %s",
  u8"Anzeige %d: %s",
  u8"Οθόνη %d: %s",
  u8"Kijelző %d: %s",
  u8"Display %d: %s",
  u8"ディスプレイ %d: %s",
  u8"디스플레이 %d: %s",
  u8"Skjerm %d: %s",
  u8"Ekran %d: %s",
  u8"Ecrã %d: %s",
  u8"Tela %d: %s",
  u8"Afișaj %d: %s",
  u8"Дисплей %d: %s",
  u8"Pantalla %d: %s",
  u8"Pantalla %d: %s",
  u8"Skärm %d: %s",
  u8"จอภาพ %d: %s",
  u8"Ekran %d: %s",
  u8"Дисплей %d: %s",
  u8"Màn hình %d: %s",
  u8"Zaslon %d: %s",
  u8"Tampilan %d: %s",
  u8"Paparan %d: %s",
};

const char translationDisplayDetailFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Display %d  : %s  |  %s  |  %sbpc  |  SDR white: %s",
  u8"الشاشة %d  : %s  |  %s  |  %sbpc  |  أبيض SDR: %s",
  u8"Дисплей %d  : %s  |  %s  |  %sbpc  |  бяло SDR: %s",
  u8"显示器 %d  ：%s  |  %s  |  %sbpc  |  SDR 白点：%s",
  u8"顯示器 %d  ：%s  |  %s  |  %sbpc  |  SDR 白點：%s",
  u8"Obrazovka %d  : %s  |  %s  |  %sbpc  |  SDR bílá: %s",
  u8"Skærm %d  : %s  |  %s  |  %sbpc  |  SDR-hvid: %s",
  u8"Weergave %d  : %s  |  %s  |  %sbpc  |  SDR-wit: %s",
  u8"Näyttö %d  : %s  |  %s  |  %sbpc  |  SDR-valkoinen: %s",
  u8"Écran %d  : %s  |  %s  |  %sbpc  |  blanc SDR : %s",
  u8"Anzeige %d  : %s  |  %s  |  %sbpc  |  SDR-Weiß: %s",
  u8"Οθόνη %d  : %s  |  %s  |  %sbpc  |  λευκό SDR: %s",
  u8"Kijelző %d  : %s  |  %s  |  %sbpc  |  SDR fehér: %s",
  u8"Display %d  : %s  |  %s  |  %sbpc  |  bianco SDR: %s",
  u8"ディスプレイ %d  : %s  |  %s  |  %sbpc  |  SDR白: %s",
  u8"디스플레이 %d  : %s  |  %s  |  %sbpc  |  SDR 흰색: %s",
  u8"Skjerm %d  : %s  |  %s  |  %sbpc  |  SDR-hvit: %s",
  u8"Ekran %d  : %s  |  %s  |  %sbpc  |  biel SDR: %s",
  u8"Ecrã %d  : %s  |  %s  |  %sbpc  |  branco SDR: %s",
  u8"Tela %d  : %s  |  %s  |  %sbpc  |  branco SDR: %s",
  u8"Afișaj %d  : %s  |  %s  |  %sbpc  |  alb SDR: %s",
  u8"Дисплей %d  : %s  |  %s  |  %sbpc  |  SDR-белый: %s",
  u8"Pantalla %d  : %s  |  %s  |  %sbpc  |  blanco SDR: %s",
  u8"Pantalla %d  : %s  |  %s  |  %sbpc  |  blanco SDR: %s",
  u8"Skärm %d  : %s  |  %s  |  %sbpc  |  SDR-vit: %s",
  u8"จอภาพ %d  : %s  |  %s  |  %sbpc  |  ขาว SDR: %s",
  u8"Ekran %d  : %s  |  %s  |  %sbpc  |  SDR beyazı: %s",
  u8"Дисплей %d  : %s  |  %s  |  %sbpc  |  білий SDR: %s",
  u8"Màn hình %d  : %s  |  %s  |  %sbpc  |  trắng SDR: %s",
  u8"Zaslon %d  : %s  |  %s  |  %sbpc  |  SDR bijelo: %s",
  u8"Tampilan %d  : %s  |  %s  |  %sbpc  |  putih SDR: %s",
  u8"Paparan %d  : %s  |  %s  |  %sbpc  |  SDR putih: %s",
};

const char translationDisplayGamutFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"           : gamut: %s  |  TF: %s  |  range: %s  |  enc: %s",
  u8"           : النطاق اللوني: %s  |  TF: %s  |  النطاق: %s  |  الترميز: %s",
  u8"           : гама: %s  |  TF: %s  |  диапазон: %s  |  кодиране: %s",
  u8"           ：色域：%s  |  传输函数：%s  |  范围：%s  |  编码：%s",
  u8"           ：色域：%s  |  傳輸函式：%s  |  範圍：%s  |  編碼：%s",
  u8"           : gamut: %s  |  TF: %s  |  rozsah: %s  |  kód.: %s",
  u8"           : gamut: %s  |  TF: %s  |  område: %s  |  kod.: %s",
  u8"           : gamut: %s  |  TF: %s  |  bereik: %s  |  cod.: %s",
  u8"           : gamut: %s  |  TF: %s  |  alue: %s  |  kood.: %s",
  u8"           : gamut : %s  |  TF : %s  |  plage : %s  |  enc : %s",
  u8"           : Gamut: %s  |  TF: %s  |  Bereich: %s  |  Kod.: %s",
  u8"           : γκάμα: %s  |  TF: %s  |  εύρος: %s  |  κωδικοποίηση: %s",
  u8"           : színterjedelem: %s  |  TF: %s  |  tartomány: %s  |  kód: %s",
  u8"           : gamut: %s  |  TF: %s  |  intervallo: %s  |  cod.: %s",
  u8"           : 色域: %s  |  TF: %s  |  範囲: %s  |  エンコード: %s",
  u8"           : 색역: %s  |  TF: %s  |  범위: %s  |  인코딩: %s",
  u8"           : gamut: %s  |  TF: %s  |  område: %s  |  kode: %s",
  u8"           : gamut: %s  |  TF: %s  |  zakres: %s  |  kod.: %s",
  u8"           : gama: %s  |  TF: %s  |  faixa: %s  |  cod: %s",
  u8"           : gama: %s  |  TF: %s  |  faixa: %s  |  cod: %s",
  u8"           : gamă: %s  |  TF: %s  |  interval: %s  |  cod: %s",
  u8"           : охват: %s  |  TF: %s  |  диапазон: %s  |  кодир.: %s",
  u8"           : gama: %s  |  TF: %s  |  rango: %s  |  cod: %s",
  u8"           : gama: %s  |  TF: %s  |  rango: %s  |  cod: %s",
  u8"           : gamut: %s  |  TF: %s  |  intervall: %s  |  kod.: %s",
  u8"           : ขอบเขตสี: %s  |  TF: %s  |  ช่วง: %s  |  การเข้ารหัส: %s",
  u8"           : gamut: %s  |  TF: %s  |  aralık: %s  |  kodlama: %s",
  u8"           : гама: %s  |  TF: %s  |  діапазон: %s  |  кодування: %s",
  u8"           : gam màu: %s  |  TF: %s  |  dải: %s  |  mã hóa: %s",
  u8"           : gamut: %s  |  TF: %s  |  raspon: %s  |  kod.: %s",
  u8"           : gamut: %s  |  TF: %s  |  rentang: %s  |  pengodean: %s",
  u8"           : gamut: %s  |  TF: %s  |  julat: %s  |  enc: %s",
};

const char translationDisplayHdrFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | النطاق اللوني: %s",
  u8"  HDR: %s | BPC: %d | Гама: %s",
  u8"  HDR：%s | BPC：%d | 色域：%s",
  u8"  HDR：%s | BPC：%d | 色域：%s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR : %s | BPC : %d | Gamut : %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | Γκάμα: %s",
  u8"  HDR: %s | BPC: %d | Színterjedelem: %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | 色域: %s",
  u8"  HDR: %s | BPC: %d | 색역: %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | Gama: %s",
  u8"  HDR: %s | BPC: %d | Gama: %s",
  u8"  HDR: %s | BPC: %d | Gamă: %s",
  u8"  HDR: %s | BPC: %d | Охват: %s",
  u8"  HDR: %s | BPC: %d | Gama: %s",
  u8"  HDR: %s | BPC: %d | Gama: %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | ขอบเขตสี: %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | Гама: %s",
  u8"  HDR: %s | BPC: %d | Gam màu: %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
  u8"  HDR: %s | BPC: %d | Gamut: %s",
};

const char translationDisplayTfFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"  TF: %s | Range: %s | Encoding: %s",
  u8"  TF: %s | النطاق: %s | الترميز: %s",
  u8"  TF: %s | Диапазон: %s | Кодиране: %s",
  u8"  传输函数：%s | 范围：%s | 编码：%s",
  u8"  傳輸函式：%s | 範圍：%s | 編碼：%s",
  u8"  TF: %s | Rozsah: %s | Kódování: %s",
  u8"  TF: %s | Område: %s | Kodning: %s",
  u8"  TF: %s | Bereik: %s | Codering: %s",
  u8"  TF: %s | Alue: %s | Koodaus: %s",
  u8"  TF : %s | Plage : %s | Encodage : %s",
  u8"  TF: %s | Bereich: %s | Kodierung: %s",
  u8"  TF: %s | Εύρος: %s | Κωδικοποίηση: %s",
  u8"  TF: %s | Tartomány: %s | Kódolás: %s",
  u8"  TF: %s | Intervallo: %s | Codifica: %s",
  u8"  TF: %s | 範囲: %s | エンコード: %s",
  u8"  TF: %s | 범위: %s | 인코딩: %s",
  u8"  TF: %s | Område: %s | Koding: %s",
  u8"  TF: %s | Zakres: %s | Kodowanie: %s",
  u8"  TF: %s | Faixa: %s | Codificação: %s",
  u8"  TF: %s | Faixa: %s | Codificação: %s",
  u8"  TF: %s | Interval: %s | Codificare: %s",
  u8"  TF: %s | Диапазон: %s | Кодировка: %s",
  u8"  TF: %s | Rango: %s | Codificación: %s",
  u8"  TF: %s | Rango: %s | Codificación: %s",
  u8"  TF: %s | Intervall: %s | Kodning: %s",
  u8"  TF: %s | ช่วง: %s | การเข้ารหัส: %s",
  u8"  TF: %s | Aralık: %s | Kodlama: %s",
  u8"  TF: %s | Діапазон: %s | Кодування: %s",
  u8"  TF: %s | Dải: %s | Mã hóa: %s",
  u8"  TF: %s | Raspon: %s | Kodiranje: %s",
  u8"  TF: %s | Rentang: %s | Pengodean: %s",
  u8"  TF: %s | Julat: %s | Pengekodan: %s",
};

const char translationDisplayNA[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Display    : N/A",
  u8"الشاشة     : N/A",
  u8"Дисплей    : N/A",
  u8"显示器    ：不可用",
  u8"顯示器    ：不適用",
  u8"Obrazovka  : N/D",
  u8"Skærm     : N/A",
  u8"Weergave   : N/B",
  u8"Näyttö    : N/A",
  u8"Écran      : N/D",
  u8"Anzeige    : N/V",
  u8"Οθόνη      : N/A",
  u8"Kijelző    : N/A",
  u8"Display    : N/D",
  u8"ディスプレイ     : N/A",
  u8"디스플레이      : N/A",
  u8"Skjerm     : N/A",
  u8"Ekran      : N/D",
  u8"Ecrã       : N/D",
  u8"Tela       : N/D",
  u8"Afișaj     : N/A",
  u8"Дисплей    : Н/Д",
  u8"Pantalla   : N/D",
  u8"Pantalla   : N/D",
  u8"Skärm      : N/A",
  u8"จอภาพ          : N/A",
  u8"Ekran      : Yok",
  u8"Дисплей    : N/A",
  u8"Màn hình        : N/A",
  u8"Zaslon     : N/D",
  u8"Tampilan    : N/A",
  u8"Paparan    : N/A",
};

const char translationNoDisplayInfo[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"No display info available",
  u8"معلومات الشاشة غير متاحة",
  u8"Информацията за дисплея не е налична",
  u8"没有可用的显示信息",
  u8"沒有可用的顯示資訊",
  u8"Nejsou dostupné informace o obrazovce",
  u8"Ingen skærminfo tilgængelig",
  u8"Geen weergave-info beschikbaar",
  u8"Näyttötietoja ei saatavilla",
  u8"Aucune info d’affichage disponible",
  u8"Keine Anzeigeinformationen verfügbar",
  u8"Δεν υπάρχουν διαθέσιμες πληροφορίες οθόνης",
  u8"Nem érhetők el kijelzőinformációk",
  u8"Nessuna informazione display disponibile",
  u8"ディスプレイ情報は利用できません",
  u8"디스플레이 정보를 사용할 수 없습니다",
  u8"Ingen skjerminfo tilgjengelig",
  u8"Brak informacji o wyświetlaniu",
  u8"Nenhuma informação da ecrã disponível",
  u8"Nenhuma informação da tela disponível",
  u8"Nu sunt disponibile informații despre afișaj",
  u8"Сведения о дисплее недоступны",
  u8"No hay información de pantalla disponible",
  u8"No hay información de pantalla disponible",
  u8"Ingen bildskärmsinformation tillgänglig",
  u8"ไม่มีข้อมูลจอภาพ",
  u8"Görüntü bilgisi yok",
  u8"Информація про дисплей недоступна",
  u8"Không có thông tin màn hình",
  u8"Nema dostupnih informacija o zaslonu",
  u8"Info tampilan tidak tersedia",
  u8"Tiada maklumat paparan tersedia",
};

const char translationSdrWhiteScaleFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"SDR white scale: %.2f",
  u8"مقياس أبيض SDR: %.2f",
  u8"Мащаб на бялото SDR: %.2f",
  u8"SDR 白点比例：%.2f",
  u8"SDR 白點比例：%.2f",
  u8"Měřítko SDR bílé: %.2f",
  u8"SDR-hvid skala: %.2f",
  u8"SDR-wit schaal: %.2f",
  u8"SDR-valkoisen skaala: %.2f",
  u8"Échelle du blanc SDR : %.2f",
  u8"SDR-Weiß-Skala: %.2f",
  u8"Κλίμακα λευκού SDR: %.2f",
  u8"SDR fehér skála: %.2f",
  u8"Scala bianco SDR: %.2f",
  u8"SDR白スケール: %.2f",
  u8"SDR 흰색 스케일: %.2f",
  u8"SDR-hvit skala: %.2f",
  u8"Skala bieli SDR: %.2f",
  u8"Escala de branco SDR: %.2f",
  u8"Escala de branco SDR: %.2f",
  u8"Scală alb SDR: %.2f",
  u8"Масштаб SDR-белого: %.2f",
  u8"Escala de blanco SDR: %.2f",
  u8"Escala de blanco SDR: %.2f",
  u8"SDR-vit skala: %.2f",
  u8"สเกลขาว SDR: %.2f",
  u8"SDR beyaz ölçeği: %.2f",
  u8"Масштаб білого SDR: %.2f",
  u8"Tỷ lệ trắng SDR: %.2f",
  u8"Skala SDR bijelog: %.2f",
  u8"Skala putih SDR: %.2f",
  u8"Skala putih SDR: %.2f",
};

const char translationEmuSdrWhiteFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Emu SDR white: %.2fx  (%d nits)",
  u8"أبيض SDR للمحاكي: %.2fx  (%d شدة)",
  u8"Бяло SDR на емулатора: %.2fx  (%d нита)",
  u8"模拟器 SDR 白点：%.2fx（%d 尼特）",
  u8"模擬器 SDR 白點：%.2fx（%d 尼特）",
  u8"SDR bílá emulátoru: %.2fx  (%d nits)",
  u8"Emulator-SDR-hvid: %.2fx  (%d nits)",
  u8"Emulator-SDR-wit: %.2fx  (%d nits)",
  u8"Emulaattorin SDR-valkoinen: %.2fx  (%d nits)",
  u8"Blanc SDR ému : %.2fx  (%d nits)",
  u8"Emulator-SDR-Weiß: %.2fx  (%d nits)",
  u8"Λευκό SDR εξομοιωτή: %.2fx  (%d nits)",
  u8"Emulátor SDR fehér: %.2fx  (%d nit)",
  u8"Bianco SDR emulatore: %.2fx  (%d nit)",
  u8"エミュレーターSDR白: %.2fx  (%d nits)",
  u8"에뮬레이터 SDR 흰색: %.2fx  (%d 니트)",
  u8"Emulator-SDR-hvit: %.2fx  (%d nits)",
  u8"Biel SDR emulatora: %.2fx  (%d nitów)",
  u8"Branco SDR do emulador: %.2fx  (%d nits)",
  u8"Branco SDR do emulador: %.2fx  (%d nits)",
  u8"Alb SDR emulator: %.2fx  (%d nits)",
  u8"SDR-белый эмулятора: %.2fx  (%d нит)",
  u8"Blanco SDR del emulador: %.2fx  (%d nits)",
  u8"Blanco SDR del emulador: %.2fx  (%d nits)",
  u8"Emulator-SDR-vit: %.2fx  (%d nits)",
  u8"สีขาว SDR ของอีมูเลเตอร์: %.2fx  (%d nits)",
  u8"Emülatör SDR beyazı: %.2fx  (%d nit)",
  u8"Білий SDR емулятора: %.2fx  (%d ніт)",
  u8"Trắng SDR trình giả lập: %.2fx  (%d nit)",
  u8"SDR bijelo emulatora: %.2fx  (%d nita)",
  u8"Putih SDR emulator: %.2fx  (%d nit)",
  u8"Putih SDR emulator: %.2fx  (%d nits)",
};

const char translationHdrOutputSettings[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"HDR / SDR Output Settings",
  u8"إعدادات إخراج HDR / SDR",
  u8"Настройки за изход HDR / SDR",
  u8"HDR / SDR 输出设置",
  u8"HDR / SDR 輸出設定",
  u8"Nastavení výstupu HDR / SDR",
  u8"HDR-/SDR-outputindstillinger",
  u8"HDR-/SDR-uitvoerinstellingen",
  u8"HDR-/SDR-lähtöasetukset",
  u8"Paramètres de sortie HDR / SDR",
  u8"HDR-/SDR-Ausgabeeinstellungen",
  u8"Ρυθμίσεις εξόδου HDR / SDR",
  u8"HDR / SDR kimeneti beállítások",
  u8"Impostazioni uscita HDR / SDR",
  u8"HDR / SDR 出力設定",
  u8"HDR / SDR 출력 설정",
  u8"HDR-/SDR-utgangsinnstillinger",
  u8"Ustawienia wyjścia HDR / SDR",
  u8"Definições de saída HDR / SDR",
  u8"Configurações de saída HDR / SDR",
  u8"Setări ieșire HDR / SDR",
  u8"Настройки вывода HDR / SDR",
  u8"Configuración de salida HDR / SDR",
  u8"Configuración de salida HDR / SDR",
  u8"HDR-/SDR-utgångsinställningar",
  u8"การตั้งค่าเอาต์พุต HDR / SDR",
  u8"HDR / SDR Çıkış Ayarları",
  u8"Налаштування виходу HDR / SDR",
  u8"Cài đặt đầu ra HDR / SDR",
  u8"Postavke izlaza HDR / SDR",
  u8"Pengaturan keluaran HDR / SDR",
  u8"Tetapan Output HDR / SDR",
};

const char translationOutputColorSpace[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Output color space",
  u8"مساحة ألوان الإخراج",
  u8"Цветово пространство на изхода",
  u8"输出色彩空间",
  u8"輸出色彩空間",
  u8"Výstupní barevný prostor",
  u8"Output-farverum",
  u8"Uitvoer kleurruimte",
  u8"Lähtöväriavaruus",
  u8"Espace colorimétrique de sortie",
  u8"Ausgabefarbraum",
  u8"Χώρος χρώματος εξόδου",
  u8"Kimeneti színtér",
  u8"Spazio colore uscita",
  u8"出力色空間",
  u8"출력 색 공간",
  u8"Utgangsfargerom",
  u8"Przestrzeń kolorów wyjścia",
  u8"Espaço de cor da saída",
  u8"Espaço de cor da saída",
  u8"Spațiu de culoare ieșire",
  u8"Цветовое пространство вывода",
  u8"Espacio de color de salida",
  u8"Espacio de color de salida",
  u8"Utgångsfärgrymd",
  u8"ปริภูมิสีเอาต์พุต",
  u8"Çıkış renk uzayı",
  u8"Кольоровий простір виходу",
  u8"Không gian màu đầu ra",
  u8"Izlazni prostor boja",
  u8"Ruang warna keluaran",
  u8"Ruang warna output",
};

const char translationUseOsSdrWhite[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Use OS SDR reference white",
  u8"استخدام أبيض مرجع SDR لنظام التشغيل",
  u8"Използване на референтното бяло SDR на ОС",
  u8"使用系统 SDR 参考白点",
  u8"使用系統 SDR 參考白點",
  u8"Použít referenční SDR bílou OS",
  u8"Brug OS SDR-referencehvid",
  u8"OS SDR-referentiewit gebruiken",
  u8"Käytä käyttöjärjestelmän SDR-viitevalkoista",
  u8"Utiliser le blanc de référence SDR du système",
  u8"OS-SDR-Referenzweiß verwenden",
  u8"Χρήση λευκού αναφοράς SDR του OS",
  u8"OS SDR referenciafehér használata",
  u8"Usa bianco di riferimento SDR del sistema",
  u8"OSのSDR基準白を使用",
  u8"OS SDR 기준 흰색 사용",
  u8"Bruk OS SDR-referansehvitt",
  u8"Użyj referencyjnej bieli SDR systemu",
  u8"Usar branco de referência SDR do sistema",
  u8"Usar branco de referência SDR do sistema",
  u8"Folosește albul de referință SDR al OS",
  u8"Использовать системный эталон белого SDR",
  u8"Usar blanco de referencia SDR del sistema",
  u8"Usar blanco de referencia SDR del sistema",
  u8"Använd OS SDR-referensvit",
  u8"ใช้สีขาวอ้างอิง SDR ของ OS",
  u8"İşletim sistemi SDR referans beyazını kullan",
  u8"Використовувати еталонний білий SDR ОС",
  u8"Dùng trắng tham chiếu SDR của OS",
  u8"Koristi referentno SDR bijelo OS-a",
  u8"Gunakan putih acuan SDR OS",
  u8"Gunakan putih rujukan SDR OS",
};

const char translationSdrReferenceWhite[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"SDR reference white (nits)",
  u8"أبيض مرجع SDR (شدة)",
  u8"Референтно бяло SDR (нита)",
  u8"SDR 参考白点（尼特）",
  u8"SDR 參考白點（尼特）",
  u8"Referenční SDR bílá (nits)",
  u8"SDR-referencehvid (nits)",
  u8"SDR-referentiewit (nits)",
  u8"SDR-viitevalkoinen (nits)",
  u8"Blanc de référence SDR (nits)",
  u8"SDR-Referenzweiß (nits)",
  u8"Λευκό αναφοράς SDR (nits)",
  u8"SDR referenciafehér (nit)",
  u8"Bianco di riferimento SDR (nit)",
  u8"SDR基準白 (nits)",
  u8"SDR 기준 흰색 (니트)",
  u8"SDR-referansehvitt (nits)",
  u8"Referencyjna biel SDR (nity)",
  u8"Branco de referência SDR (nits)",
  u8"Branco de referência SDR (nits)",
  u8"Alb de referință SDR (nits)",
  u8"Эталон белого SDR (нит)",
  u8"Blanco de referencia SDR (nits)",
  u8"Blanco de referencia SDR (nits)",
  u8"SDR-referensvit (nits)",
  u8"สีขาวอ้างอิง SDR (nits)",
  u8"SDR referans beyazı (nit)",
  u8"Еталонний білий SDR (ніт)",
  u8"Trắng tham chiếu SDR (nit)",
  u8"Referentno SDR bijelo (niti)",
  u8"Putih acuan SDR (nit)",
  u8"Putih rujukan SDR (nits)",
};

const char translationHlgTargetPeak[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"HLG target peak (nits)",
  u8"ذروة هدف HLG (شدة)",
  u8"Целеви пик HLG (нита)",
  u8"HLG 目标峰值（尼特）",
  u8"HLG 目標峰值（尼特）",
  u8"Cílový vrchol HLG (nits)",
  u8"HLG-målspids (nits)",
  u8"HLG-doelpiek (nits)",
  u8"HLG-tavoitehuippu (nits)",
  u8"Pic cible HLG (nits)",
  u8"HLG-Zielspitze (nits)",
  u8"Κορυφή στόχου HLG (nits)",
  u8"HLG célcsúcs (nit)",
  u8"Picco target HLG (nit)",
  u8"HLG目標ピーク (nits)",
  u8"HLG 목표 피크 (니트)",
  u8"HLG-måltopp (nits)",
  u8"Docelowy szczyt HLG (nity)",
  u8"Pico alvo HLG (nits)",
  u8"Pico alvo HLG (nits)",
  u8"Vârf țintă HLG (nits)",
  u8"Целевой пик HLG (нит)",
  u8"Pico objetivo HLG (nits)",
  u8"Pico objetivo HLG (nits)",
  u8"HLG-måltopp (nits)",
  u8"จุดสูงสุดเป้าหมาย HLG (nits)",
  u8"HLG hedef tepe (nit)",
  u8"Цільова пікова яскравість HLG (ніт)",
  u8"Đỉnh mục tiêu HLG (nit)",
  u8"Ciljni vrh HLG (niti)",
  u8"Puncak target HLG (nit)",
  u8"Puncak sasaran HLG (nits)",
};

const char translationSettingsReadOnlyV18[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Settings are read-only: emulator bridge ABI v18 is required.",
  u8"الإعدادات للقراءة فقط: يلزم جسر محاكي ABI v18.",
  u8"Настройките са само за четене: необходим е мост към емулатора с ABI v18.",
  u8"设置只读：需要模拟器桥接 ABI v18。",
  u8"設定唯讀：需要模擬器橋接 ABI v18。",
  u8"Nastavení jsou jen pro čtení: je vyžadován most emulátoru ABI v18.",
  u8"Indstillinger er skrivebeskyttede: emulatorbro ABI v18 kræves.",
  u8"Instellingen zijn alleen-lezen: emulatorbrug ABI v18 is vereist.",
  u8"Asetukset ovat vain luku -tilassa: emulaattorisilta ABI v18 vaaditaan.",
  u8"Paramètres en lecture seule : le pont de l’émulateur ABI v18 est requis.",
  u8"Einstellungen sind schreibgeschützt: Emulator-Brücke ABI v18 erforderlich.",
  u8"Οι ρυθμίσεις είναι μόνο για ανάγνωση: απαιτείται γέφυρα εξομοιωτή ABI v18.",
  u8"A beállítások csak olvashatók: emulátor híd ABI v18 szükséges.",
  u8"Impostazioni di sola lettura: è richiesta la bridge emulatore ABI v18.",
  u8"設定は読み取り専用です: エミュレーターブリッジ ABI v18 が必要です。",
  u8"설정은 읽기 전용입니다: 에뮬레이터 브리지 ABI v18이 필요합니다.",
  u8"Innstillingene er skrivebeskyttet: emulatorbro ABI v18 kreves.",
  u8"Ustawienia są tylko do odczytu: wymagany jest most emulatora ABI v18.",
  u8"Definições somente leitura: é necessário o bridge do emulador ABI v18.",
  u8"Configurações somente leitura: é necessário o bridge do emulador ABI v18.",
  u8"Setările sunt doar pentru citire: este necesară puntea emulatorului ABI v18.",
  u8"Настройки доступны только для чтения: требуется мост эмулятора ABI v18.",
  u8"Configuración de solo lectura: se requiere el puente del emulador ABI v18.",
  u8"Configuración de solo lectura: se requiere el puente del emulador ABI v18.",
  u8"Inställningarna är skrivskyddade: emulatorbrygga ABI v18 krävs.",
  u8"การตั้งค่าเป็นแบบอ่านอย่างเดียว: ต้องใช้บริดจ์อีมูเลเตอร์ ABI v18",
  u8"Ayarlar salt okunur: emülatör köprüsü ABI v18 gerekli.",
  u8"Налаштування лише для читання: потрібен міст емулятора ABI v18.",
  u8"Cài đặt chỉ đọc: cần cầu trình giả lập ABI v18.",
  u8"Postavke su samo za čitanje: potreban je most emulatora ABI v18.",
  u8"Pengaturan hanya-baca: diperlukan jembatan emulator ABI v18.",
  u8"Tetapan hanya boleh dibaca: jambatan emulator ABI v18 diperlukan.",
};

const char translationHdrDynamicMetadataNotInferred[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"HDR10+ and Dolby Vision dynamic metadata are not inferred.",
  u8"لا يتم استنتاج البيانات الوصفية الديناميكية لـ HDR10+ وDolby Vision.",
  u8"Динамичните метаданни HDR10+ и Dolby Vision не се извеждат.",
  u8"不会推断 HDR10+ 和 Dolby Vision 动态元数据。",
  u8"不會推斷 HDR10+ 與 Dolby Vision 動態中繼資料。",
  u8"Dynamická metadata HDR10+ a Dolby Vision nejsou odvozována.",
  u8"Dynamiske metadata for HDR10+ og Dolby Vision udledes ikke.",
  u8"Dynamische metadata van HDR10+ en Dolby Vision worden niet afgeleid.",
  u8"HDR10+- ja Dolby Vision -dynamiikkametatietoja ei päätellä.",
  u8"Les métadonnées dynamiques HDR10+ et Dolby Vision ne sont pas déduites.",
  u8"Dynamische Metadaten von HDR10+ und Dolby Vision werden nicht abgeleitet.",
  u8"Τα δυναμικά μεταδεδομένα HDR10+ και Dolby Vision δεν εξάγονται.",
  u8"A HDR10+ és Dolby Vision dinamikus metaadatai nem kerülnek kikövetkeztetésre.",
  u8"I metadati dinamici HDR10+ e Dolby Vision non vengono dedotti.",
  u8"HDR10+ と Dolby Vision の動的メタデータは推定されません。",
  u8"HDR10+ 및 Dolby Vision 동적 메타데이터는 추론되지 않습니다.",
  u8"Dynamiske metadata for HDR10+ og Dolby Vision blir ikke utledet.",
  u8"Dynamiczne metadane HDR10+ i Dolby Vision nie są wywnioskowane.",
  u8"Metadados dinâmicos HDR10+ e Dolby Vision não são inferidos.",
  u8"Metadados dinâmicos HDR10+ e Dolby Vision não são inferidos.",
  u8"Metadatele dinamice HDR10+ și Dolby Vision nu sunt deduse.",
  u8"Динамические метаданные HDR10+ и Dolby Vision не выводятся.",
  u8"No se infieren metadatos dinámicos de HDR10+ y Dolby Vision.",
  u8"No se infieren metadatos dinámicos de HDR10+ y Dolby Vision.",
  u8"Dynamiska metadata för HDR10+ och Dolby Vision härleds inte.",
  u8"ไม่ได้อนุมานเมตาดาต้าแบบไดนามิกของ HDR10+ และ Dolby Vision",
  u8"HDR10+ ve Dolby Vision dinamik meta verileri çıkarılmaz.",
  u8"Динамічні метадані HDR10+ і Dolby Vision не визначаються.",
  u8"Không suy luận siêu dữ liệu động HDR10+ và Dolby Vision.",
  u8"Dinamički metapodaci HDR10+ i Dolby Vision ne izvode se.",
  u8"Metadata dinamis HDR10+ dan Dolby Vision tidak disimpulkan.",
  u8"Metadata dinamik HDR10+ dan Dolby Vision tidak disimpulkan.",
};

const char translationHlgStaticTransfer[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"HLG is a static transfer; HDR10+ and Dolby Vision metadata are not inferred.",
  u8"HLG نقل ثابت؛ لا يتم استنتاج بيانات HDR10+ وDolby Vision الوصفية.",
  u8"HLG е статичен пренос; метаданните HDR10+ и Dolby Vision не се извеждат.",
  u8"HLG 是静态传输；不会推断 HDR10+ 和 Dolby Vision 元数据。",
  u8"HLG 是靜態傳輸；不會推斷 HDR10+ 與 Dolby Vision 中繼資料。",
  u8"HLG je statický přenos; metadata HDR10+ a Dolby Vision nejsou odvozována.",
  u8"HLG er en statisk overførsel; HDR10+- og Dolby Vision-metadata udledes ikke.",
  u8"HLG is een statische overdracht; HDR10+- en Dolby Vision-metadata worden niet afgeleid.",
  u8"HLG on staattinen siirto; HDR10+- ja Dolby Vision -metatietoja ei päätellä.",
  u8"HLG est un transfert statique ; les métadonnées HDR10+ et Dolby Vision ne sont pas déduites.",
  u8"HLG ist eine statische Übertragung; HDR10+- und Dolby-Vision-Metadaten werden nicht abgeleitet.",
  u8"Το HLG είναι στατική μεταφορά· τα μεταδεδομένα HDR10+ και Dolby Vision δεν εξάγονται.",
  u8"A HLG statikus átvitel; a HDR10+ és Dolby Vision metaadatai nem kerülnek kikövetkeztetésre.",
  u8"HLG è un trasferimento statico; i metadati HDR10+ e Dolby Vision non vengono dedotti.",
  u8"HLGは静的転送です。HDR10+ と Dolby Vision のメタデータは推定されません。",
  u8"HLG는 정적 전송입니다. HDR10+ 및 Dolby Vision 메타데이터는 추론되지 않습니다.",
  u8"HLG er en statisk overføring; HDR10+- og Dolby Vision-metadata blir ikke utledet.",
  u8"HLG to transfer statyczny; metadane HDR10+ i Dolby Vision nie są wywnioskowane.",
  u8"HLG é uma transferência estática; metadados HDR10+ e Dolby Vision não são inferidos.",
  u8"HLG é uma transferência estática; metadados HDR10+ e Dolby Vision não são inferidos.",
  u8"HLG este o transferare statică; metadatele HDR10+ și Dolby Vision nu sunt deduse.",
  u8"HLG — статическая передача; метаданные HDR10+ и Dolby Vision не выводятся.",
  u8"HLG es una transferencia estática; no se infieren metadatos de HDR10+ y Dolby Vision.",
  u8"HLG es una transferencia estática; no se infieren metadatos de HDR10+ y Dolby Vision.",
  u8"HLG är en statisk överföring; HDR10+- och Dolby Vision-metadata härleds inte.",
  u8"HLG เป็นการถ่ายโอนแบบคงที่ จะไม่มีการอนุมานเมตาดาต้า HDR10+ และ Dolby Vision",
  u8"HLG statik bir aktarımdır; HDR10+ ve Dolby Vision meta verileri çıkarılmaz.",
  u8"HLG — це статична передача; метадані HDR10+ і Dolby Vision не визначаються.",
  u8"HLG là truyền tĩnh; không suy luận siêu dữ liệu HDR10+ và Dolby Vision.",
  u8"HLG je statički prijenos; metapodaci HDR10+ i Dolby Vision ne izvode se.",
  u8"HLG adalah transfer statis; metadata HDR10+ dan Dolby Vision tidak disimpulkan.",
  u8"HLG ialah pemindahan statik; metadata HDR10+ dan Dolby Vision tidak disimpulkan.",
};

const char translationImageAdjustments[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Image Adjustments",
  u8"تعديلات الصورة",
  u8"Корекции на изображението",
  u8"图像调整",
  u8"影像調整",
  u8"Úpravy obrazu",
  u8"Billedjusteringer",
  u8"Beeldaanpassingen",
  u8"Kuvan säädöt",
  u8"Réglages de l’image",
  u8"Bildanpassungen",
  u8"Προσαρμογές εικόνας",
  u8"Képbeállítások",
  u8"Regolazioni immagine",
  u8"画像調整",
  u8"이미지 조정",
  u8"Bildejusteringer",
  u8"Korekcje obrazu",
  u8"Ajustes de imagem",
  u8"Ajustes de imagem",
  u8"Ajustări imagine",
  u8"Настройки изображения",
  u8"Ajustes de imagen",
  u8"Ajustes de imagen",
  u8"Bildjusteringar",
  u8"การปรับภาพ",
  u8"Görüntü Ayarları",
  u8"Коригування зображення",
  u8"Điều chỉnh hình ảnh",
  u8"Prilagodbe slike",
  u8"Penyesuaian gambar",
  u8"Pelarasan Imej",
};

const char translationBrightness[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Brightness",
  u8"السطوع",
  u8"Яркост",
  u8"亮度",
  u8"亮度",
  u8"Jas",
  u8"Lysstyrke",
  u8"Helderheid",
  u8"Kirkkaus",
  u8"Luminosité",
  u8"Helligkeit",
  u8"Φωτεινότητα",
  u8"Fényerő",
  u8"Luminosità",
  u8"明るさ",
  u8"밝기",
  u8"Lysstyrke",
  u8"Jasność",
  u8"Brilho",
  u8"Brilho",
  u8"Luminozitate",
  u8"Яркость",
  u8"Brillo",
  u8"Brillo",
  u8"Ljusstyrka",
  u8"ความสว่าง",
  u8"Parlaklık",
  u8"Яскравість",
  u8"Độ sáng",
  u8"Svjetlina",
  u8"Kecerahan",
  u8"Kecerahan",
};

const char translationContrast[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Contrast",
  u8"التباين",
  u8"Контраст",
  u8"对比度",
  u8"對比度",
  u8"Kontrast",
  u8"Kontrast",
  u8"Contrast",
  u8"Kontrasti",
  u8"Contraste",
  u8"Kontrast",
  u8"Αντίθεση",
  u8"Kontraszt",
  u8"Contrasto",
  u8"コントラスト",
  u8"대비",
  u8"Kontrast",
  u8"Kontrast",
  u8"Contraste",
  u8"Contraste",
  u8"Contrast",
  u8"Контрастность",
  u8"Contraste",
  u8"Contraste",
  u8"Kontrast",
  u8"คอนทราสต์",
  u8"Kontrast",
  u8"Контраст",
  u8"Độ tương phản",
  u8"Kontrast",
  u8"Kontras",
  u8"Kontras",
};

const char translationGamma[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Gamma",
  u8"جاما",
  u8"Гама",
  u8"伽马",
  u8"伽瑪",
  u8"Gama",
  u8"Gamma",
  u8"Gamma",
  u8"Gamma",
  u8"Gamma",
  u8"Gamma",
  u8"Γάμμα",
  u8"Gamma",
  u8"Gamma",
  u8"ガンマ",
  u8"감마",
  u8"Gamma",
  u8"Gamma",
  u8"Gama",
  u8"Gama",
  u8"Gamma",
  u8"Гамма",
  u8"Gamma",
  u8"Gamma",
  u8"Gamma",
  u8"แกมมา",
  u8"Gama",
  u8"Гама",
  u8"Gamma",
  u8"Gama",
  u8"Gamma",
  u8"Gama",
};

const char translationHdrScaleFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"HDR scale  : %.2fx  (SDR white = %d nits)",
  u8"مقياس HDR : %.2fx  (أبيض SDR = %d شدة)",
  u8"Мащаб HDR : %.2fx  (бяло SDR = %d нита)",
  u8"HDR 比例  ：%.2fx（SDR 白点 = %d 尼特）",
  u8"HDR 比例  ：%.2fx（SDR 白點 = %d 尼特）",
  u8"Měřítko HDR : %.2fx  (SDR bílá = %d nits)",
  u8"HDR-skala : %.2fx  (SDR-hvid = %d nits)",
  u8"HDR-schaal : %.2fx  (SDR-wit = %d nits)",
  u8"HDR-skaala : %.2fx  (SDR-valkoinen = %d nits)",
  u8"Échelle HDR : %.2fx  (blanc SDR = %d nits)",
  u8"HDR-Skala : %.2fx  (SDR-Weiß = %d nits)",
  u8"Κλίμακα HDR : %.2fx  (λευκό SDR = %d nits)",
  u8"HDR skála : %.2fx  (SDR fehér = %d nit)",
  u8"Scala HDR : %.2fx  (bianco SDR = %d nit)",
  u8"HDRスケール : %.2fx  (SDR白 = %d nits)",
  u8"HDR 스케일 : %.2fx  (SDR 흰색 = %d 니트)",
  u8"HDR-skala : %.2fx  (SDR-hvit = %d nits)",
  u8"Skala HDR : %.2fx  (biel SDR = %d nitów)",
  u8"Escala HDR : %.2fx  (branco SDR = %d nits)",
  u8"Escala HDR : %.2fx  (branco SDR = %d nits)",
  u8"Scală HDR : %.2fx  (alb SDR = %d nits)",
  u8"Масштаб HDR  : %.2fx  (SDR-белый = %d нит)",
  u8"Escala HDR : %.2fx  (blanco SDR = %d nits)",
  u8"Escala HDR : %.2fx  (blanco SDR = %d nits)",
  u8"HDR-skala : %.2fx  (SDR-vit = %d nits)",
  u8"สเกล HDR : %.2fx  (ขาว SDR = %d nits)",
  u8"HDR ölçeği  : %.2fx  (SDR beyazı = %d nit)",
  u8"Масштаб HDR : %.2fx  (білий SDR = %d ніт)",
  u8"Tỷ lệ HDR : %.2fx  (trắng SDR = %d nit)",
  u8"Skala HDR : %.2fx  (SDR bijelo = %d nita)",
  u8"Skala HDR : %.2fx  (putih SDR = %d nit)",
  u8"Skala HDR  : %.2fx  (putih SDR = %d nits)",
};

const char translationApiFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        ：%s（%s）",
  u8"API        ：%s（%s）",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
  u8"API        : %s  (%s)",
};

const char translationApiAddonFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"API        : ReShade Addon  |  %s",
  u8"API        : إضافة ReShade  |  %s",
  u8"API        : ReShade добавка  |  %s",
  u8"API        ：ReShade 插件  |  %s",
  u8"API        ：ReShade 外掛  |  %s",
  u8"API        : ReShade addon  |  %s",
  u8"API        : ReShade-tilføjelse  |  %s",
  u8"API        : ReShade-add-on  |  %s",
  u8"API        : ReShade-lisäosa  |  %s",
  u8"API        : ReShade Addon  |  %s",
  u8"API        : ReShade-Addon  |  %s",
  u8"API        : Πρόσθετο ReShade  |  %s",
  u8"API        : ReShade kiegészítő  |  %s",
  u8"API        : ReShade Addon  |  %s",
  u8"API        : ReShadeアドオン  |  %s",
  u8"API        : ReShade 애드온  |  %s",
  u8"API        : ReShade-tillegg  |  %s",
  u8"API        : ReShade Addon  |  %s",
  u8"API        : ReShade Addon  |  %s",
  u8"API        : ReShade Addon  |  %s",
  u8"API        : ReShade Addon  |  %s",
  u8"API        : ReShade Addon  |  %s",
  u8"API        : ReShade Addon  |  %s",
  u8"API        : ReShade Addon  |  %s",
  u8"API        : ReShade-tillägg  |  %s",
  u8"API        : ส่วนเสริม ReShade  |  %s",
  u8"API        : ReShade Eklentisi  |  %s",
  u8"API        : надбудова ReShade  |  %s",
  u8"API        : Tiện ích ReShade  |  %s",
  u8"API        : ReShade dodatak  |  %s",
  u8"API        : Addon ReShade  |  %s",
  u8"API        : ReShade Addon  |  %s",
};

const char translationEmuBuildFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Emu build  : %s",
  u8"إصدار المحاكي: %s",
  u8"Билд на емулатора: %s",
  u8"模拟器版本：%s",
  u8"模擬器版本：%s",
  u8"Build emulátoru: %s",
  u8"Emulator-build: %s",
  u8"Emulator-build: %s",
  u8"Emulaattorin build: %s",
  u8"Build ému  : %s",
  u8"Emulator-Build: %s",
  u8"Έκδοση εξομοιωτή: %s",
  u8"Emulátor build: %s",
  u8"Build emulatore: %s",
  u8"エミュレータービルド: %s",
  u8"에뮬레이터 빌드: %s",
  u8"Emulatorbygg: %s",
  u8"Kompilacja emulatora: %s",
  u8"Compilação do emulador: %s",
  u8"Compilação do emulador: %s",
  u8"Build emulator: %s",
  u8"Сборка эмулятора: %s",
  u8"Compilación del emulador: %s",
  u8"Compilación del emulador: %s",
  u8"Emulatorbygge: %s",
  u8"บิลด์อีมูเลเตอร์: %s",
  u8"Emülatör derlemesi: %s",
  u8"Збірка емулятора: %s",
  u8"Bản dựng trình giả lập: %s",
  u8"Build emulatora: %s",
  u8"Build emulator: %s",
  u8"Binaan emu  : %s",
};

const char translationBuildDateFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Build date : %s",
  u8"تاريخ الإصدار: %s",
  u8"Дата на билда: %s",
  u8"构建日期：%s",
  u8"建置日期：%s",
  u8"Datum buildu: %s",
  u8"Builddato: %s",
  u8"Builddatum: %s",
  u8"Build-päivä: %s",
  u8"Date de build : %s",
  u8"Build-Datum: %s",
  u8"Ημερομηνία έκδοσης: %s",
  u8"Build dátum: %s",
  u8"Data build: %s",
  u8"ビルド日: %s",
  u8"빌드 날짜: %s",
  u8"Byggedato: %s",
  u8"Data kompilacji: %s",
  u8"Data de compilação: %s",
  u8"Data de compilação: %s",
  u8"Data build-ului: %s",
  u8"Дата сборки: %s",
  u8"Fecha de compilación: %s",
  u8"Fecha de compilación: %s",
  u8"Byggdatum: %s",
  u8"วันที่บิลด์: %s",
  u8"Derleme tarihi: %s",
  u8"Дата збірки: %s",
  u8"Ngày dựng: %s",
  u8"Datum builda: %s",
  u8"Tanggal build: %s",
  u8"Tarikh binaan : %s",
};

const char translationSwapchainFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"交换链    ：%s",
  u8"交換鏈    ：%s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
  u8"Swapchain  : %s",
};

const char translationSwapchainNA[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/A",
  u8"交换链    ：不可用",
  u8"交換鏈    ：不適用",
  u8"Swapchain  : N/D",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/B",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/D",
  u8"Swapchain  : N/V",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/D",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/D",
  u8"Swapchain  : N/D",
  u8"Swapchain  : N/D",
  u8"Swapchain  : N/A",
  u8"Swapchain  : Н/Д",
  u8"Swapchain  : N/D",
  u8"Swapchain  : N/D",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/A",
  u8"Swapchain  : Yok",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/D",
  u8"Swapchain  : N/A",
  u8"Swapchain  : N/A",
};

const char translationDetailFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           ：%s",
  u8"           ：%s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
  u8"           : %s",
};

const char translationSwapchainOverrideFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"           : Swapchain_Override=%s (user config)",
  u8"           : Swapchain_Override=%s (إعداد المستخدم)",
  u8"           : Swapchain_Override=%s (потребителска конфигурация)",
  u8"           ：Swapchain_Override=%s（用户配置）",
  u8"           ：Swapchain_Override=%s（使用者設定）",
  u8"           : Swapchain_Override=%s (uživatelská konfigurace)",
  u8"           : Swapchain_Override=%s (brugerkonfiguration)",
  u8"           : Swapchain_Override=%s (gebruikersconfiguratie)",
  u8"           : Swapchain_Override=%s (käyttäjän asetukset)",
  u8"           : Swapchain_Override=%s (config utilisateur)",
  u8"           : Swapchain_Override=%s (Benutzerkonfiguration)",
  u8"           : Swapchain_Override=%s (ρύθμιση χρήστη)",
  u8"           : Swapchain_Override=%s (felhasználói konfiguráció)",
  u8"           : Swapchain_Override=%s (configurazione utente)",
  u8"           : Swapchain_Override=%s (ユーザー設定)",
  u8"           : Swapchain_Override=%s (사용자 구성)",
  u8"           : Swapchain_Override=%s (brukerkonfigurasjon)",
  u8"           : Swapchain_Override=%s (konfiguracja użytkownika)",
  u8"           : Swapchain_Override=%s (definição do utilizador)",
  u8"           : Swapchain_Override=%s (configuração do usuário)",
  u8"           : Swapchain_Override=%s (configurație utilizator)",
  u8"           : Swapchain_Override=%s (пользовательская настройка)",
  u8"           : Swapchain_Override=%s (configuración de usuario)",
  u8"           : Swapchain_Override=%s (configuración de usuario)",
  u8"           : Swapchain_Override=%s (användarkonfiguration)",
  u8"           : Swapchain_Override=%s (การกำหนดค่าผู้ใช้)",
  u8"           : Swapchain_Override=%s (kullanıcı yapılandırması)",
  u8"           : Swapchain_Override=%s (конфігурація користувача)",
  u8"           : Swapchain_Override=%s (cấu hình người dùng)",
  u8"           : Swapchain_Override=%s (korisnička konfiguracija)",
  u8"           : Swapchain_Override=%s (konfigurasi pengguna)",
  u8"           : Swapchain_Override=%s (konfigurasi pengguna)",
};

const char translationSrgbCorrectionFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"sRGB corr. : %s  — %s",
  u8"تصحيح sRGB : %s  — %s",
  u8"sRGB корекция : %s  — %s",
  u8"sRGB 校正  ：%s  — %s",
  u8"sRGB 校正  ：%s  — %s",
  u8"sRGB korekce : %s  — %s",
  u8"sRGB-korr. : %s  — %s",
  u8"sRGB-corr. : %s  — %s",
  u8"sRGB-korj. : %s  — %s",
  u8"Corr. sRGB : %s  — %s",
  u8"sRGB-Korr. : %s  — %s",
  u8"Διόρθωση sRGB : %s  — %s",
  u8"sRGB korrekció : %s  — %s",
  u8"Corr. sRGB : %s  — %s",
  u8"sRGB補正 : %s  — %s",
  u8"sRGB 보정 : %s  — %s",
  u8"sRGB-korr. : %s  — %s",
  u8"Korekcja sRGB : %s  — %s",
  u8"Correção sRGB : %s  — %s",
  u8"Correção sRGB : %s  — %s",
  u8"Corecție sRGB : %s  — %s",
  u8"Корр. sRGB : %s  — %s",
  u8"Corrección sRGB : %s  — %s",
  u8"Corrección sRGB : %s  — %s",
  u8"sRGB-korr. : %s  — %s",
  u8"การแก้ไข sRGB : %s  — %s",
  u8"sRGB düzelt. : %s  — %s",
  u8"Корекція sRGB : %s  — %s",
  u8"Hiệu chỉnh sRGB : %s  — %s",
  u8"sRGB korekcija : %s  — %s",
  u8"Koreksi sRGB : %s  — %s",
  u8"Pembetulan sRGB : %s  — %s",
};

const char translationHasLobby[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Has Lobby",
  u8"لديه لوبي",
  u8"Има лоби",
  u8"有大厅",
  u8"有大廳",
  u8"Má lobby",
  u8"Har lobby",
  u8"Heeft lobby",
  u8"On lobbi",
  u8"A un salon",
  u8"Hat Lobby",
  u8"Έχει lobby",
  u8"Van lobbyja",
  u8"Ha una lobby",
  u8"ロビーあり",
  u8"로비 있음",
  u8"Har lobby",
  u8"Ma lobby",
  u8"Tem lobby",
  u8"Tem lobby",
  u8"Are lobby",
  u8"Есть лобби",
  u8"Tiene sala",
  u8"Tiene sala",
  u8"Har lobby",
  u8"มีล็อบบี้",
  u8"Lobisi Var",
  u8"Має лобі",
  u8"Có sảnh",
  u8"Ima lobi",
  u8"Memiliki lobi",
  u8"Ada Lobi",
};

const char translationInLobby[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"In Lobby",
  u8"في لوبي",
  u8"В лоби",
  u8"在大厅中",
  u8"在大廳中",
  u8"V lobby",
  u8"I lobby",
  u8"In lobby",
  u8"Lobbissa",
  u8"Dans un salon",
  u8"In Lobby",
  u8"Σε lobby",
  u8"Lobbyban",
  u8"Nella lobby",
  u8"ロビー内",
  u8"로비 내",
  u8"I lobby",
  u8"W lobby",
  u8"No lobby",
  u8"No lobby",
  u8"În lobby",
  u8"В лобби",
  u8"En sala",
  u8"En sala",
  u8"I lobby",
  u8"อยู่ในล็อบบี้",
  u8"Lobide",
  u8"У лобі",
  u8"Trong sảnh",
  u8"U lobiju",
  u8"Di lobi",
  u8"Dalam Lobi",
};

const char translationOwnerTag[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"[Owner]",
  u8"[المالك]",
  u8"[Собственик]",
  u8"[房主]",
  u8"[房主]",
  u8"[Vlastník]",
  u8"[Ejer]",
  u8"[Eigenaar]",
  u8"[Omistaja]",
  u8"[Propriétaire]",
  u8"[Besitzer]",
  u8"[Ιδιοκτήτης]",
  u8"[Tulajdonos]",
  u8"[Proprietario]",
  u8"[オーナー]",
  u8"[소유자]",
  u8"[Eier]",
  u8"[Właściciel]",
  u8"[Proprietário]",
  u8"[Proprietário]",
  u8"[Proprietar]",
  u8"[Владелец]",
  u8"[Propietario]",
  u8"[Propietario]",
  u8"[Ägare]",
  u8"[เจ้าของ]",
  u8"[Sahip]",
  u8"[Власник]",
  u8"[Chủ sở hữu]",
  u8"[Vlasnik]",
  u8"[Pemilik]",
  u8"[Pemilik]",
};

const char translationCopy[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Copy",
  u8"نسخ",
  u8"Копиране",
  u8"复制",
  u8"複製",
  u8"Kopírovat",
  u8"Kopiér",
  u8"Kopiëren",
  u8"Kopioi",
  u8"Copier",
  u8"Kopieren",
  u8"Αντιγραφή",
  u8"Másolás",
  u8"Copia",
  u8"コピー",
  u8"복사",
  u8"Kopier",
  u8"Kopiuj",
  u8"Copiar",
  u8"Copiar",
  u8"Copiază",
  u8"Копировать",
  u8"Copiar",
  u8"Copiar",
  u8"Kopiera",
  u8"คัดลอก",
  u8"Kopyala",
  u8"Копіювати",
  u8"Sao chép",
  u8"Kopiraj",
  u8"Salin",
  u8"Salin",
};

const char translationServerPrefix[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Server: ",
  u8"الخادم: ",
  u8"Сървър: ",
  u8"服务器：",
  u8"伺服器：",
  u8"Server: ",
  u8"Server: ",
  u8"Server: ",
  u8"Palvelin: ",
  u8"Serveur : ",
  u8"Server: ",
  u8"Διακομιστής: ",
  u8"Szerver: ",
  u8"Server: ",
  u8"サーバー: ",
  u8"서버: ",
  u8"Server: ",
  u8"Serwer: ",
  u8"Servidor: ",
  u8"Servidor: ",
  u8"Server: ",
  u8"Сервер: ",
  u8"Servidor: ",
  u8"Servidor: ",
  u8"Server: ",
  u8"เซิร์ฟเวอร์: ",
  u8"Sunucu: ",
  u8"Сервер: ",
  u8"Máy chủ: ",
  u8"Poslužitelj: ",
  u8"Server: ",
  u8"Pelayan: ",
};

const char translationSceTotalFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Total: %u downloaded, %u cached of %u",
  u8"الإجمالي: %u منزّل، %u من ذاكرة التخزين المؤقت من %u",
  u8"Общо: %u изтеглени, %u от кеша от %u",
  u8"总计：已下载 %u，已缓存 %u，共 %u",
  u8"總計：已下載 %u，已快取 %u，共 %u",
  u8"Celkem: %u staženo, %u z mezipaměti z %u",
  u8"I alt: %u downloadet, %u cachelagret af %u",
  u8"Totaal: %u gedownload, %u in cache van %u",
  u8"Yhteensä: %u ladattu, %u välimuistissa %u:sta",
  u8"Total : %u téléchargés, %u en cache sur %u",
  u8"Gesamt: %u heruntergeladen, %u von %u im Cache",
  u8"Σύνολο: %u ληφθέντα, %u από προσωρινή μνήμη από %u",
  u8"Összesen: %u letöltve, %u gyorsítótárból %u-ból",
  u8"Totale: %u scaricati, %u in cache su %u",
  u8"合計: %u ダウンロード完了、%u キャッシュ済み / %u",
  u8"전체: %u 다운로드됨, %u 캐시됨 / %u",
  u8"Totalt: %u lastet ned, %u mellomlagret av %u",
  u8"Łącznie: %u pobranych, %u w pamięci podręcznej z %u",
  u8"Total: %u transferidos, %u em cache de %u",
  u8"Total: %u baixados, %u em cache de %u",
  u8"Total: %u descărcate, %u din cache din %u",
  u8"Всего: загружено %u, в кэше %u из %u",
  u8"Total: %u descargados, %u en caché de %u",
  u8"Total: %u descargados, %u en caché de %u",
  u8"Totalt: %u nedladdade, %u cachade av %u",
  u8"รวม: ดาวน์โหลด %u, แคช %u จาก %u",
  u8"Toplam: %u indirildi, %u önbellekte, toplam %u",
  u8"Загалом: %u завантажено, %u з кешу з %u",
  u8"Tổng: %u đã tải, %u từ bộ nhớ đệm trong %u",
  u8"Ukupno: %u preuzeto, %u iz predmemorije od %u",
  u8"Total: %u diunduh, %u dari cache dari %u",
  u8"Jumlah: %u dimuat turun, %u dicache daripada %u",
};

const char translationCollectingAssetUrls[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Collecting asset URLs...",
  u8"جمع عناوين URL للأصول...",
  u8"Събиране на URL адресите на активите...",
  u8"正在收集资源 URL...",
  u8"正在收集資源 URL...",
  u8"Shromažďování URL obsahu...",
  u8"Indsamler aktiv-URLs...",
  u8"Asset-URLs verzamelen...",
  u8"Kerätään sisältö-URL-osoitteita...",
  u8"Collecte des URL des ressources...",
  u8"Inhalts-URLs werden gesammelt...",
  u8"Συλλογή URL πόρων...",
  u8"Erőforrás-URL-ek gyűjtése...",
  u8"Raccolta URL delle risorse...",
  u8"アセットURLを収集中...",
  u8"에셋 URL 수집 중...",
  u8"Samler ressurs-URL-er...",
  u8"Zbieranie adresów URL zasobów...",
  u8"Coletando URLs dos recursos...",
  u8"Coletando URLs dos recursos...",
  u8"Se colectează URL-urile resurselor...",
  u8"Сбор URL ресурсов...",
  u8"Recopilando URL de recursos...",
  u8"Recopilando URL de recursos...",
  u8"Samlar tillgångs-URL:er...",
  u8"กำลังรวบรวม URL แอสเซ็ต...",
  u8"Varlık URL’leri toplanıyor...",
  u8"Збирання URL-адрес ресурсів...",
  u8"Đang thu thập URL tài nguyên...",
  u8"Prikupljanje URL-ova resursa...",
  u8"Mengumpulkan URL aset...",
  u8"Mengumpul URL aset...",
};

const char translationUnknownValue[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Unknown",
  u8"غير معروف",
  u8"Неизвестно",
  u8"未知",
  u8"未知",
  u8"Neznámé",
  u8"Ukendt",
  u8"Onbekend",
  u8"Tuntematon",
  u8"Inconnu",
  u8"Unbekannt",
  u8"Άγνωστο",
  u8"Ismeretlen",
  u8"Sconosciuto",
  u8"不明",
  u8"알 수 없음",
  u8"Ukjent",
  u8"Nieznany",
  u8"Desconhecido",
  u8"Desconhecido",
  u8"Necunoscut",
  u8"Неизвестно",
  u8"Desconocido",
  u8"Desconocido",
  u8"Okänd",
  u8"ไม่ทราบ",
  u8"Bilinmiyor",
  u8"Невідомо",
  u8"Không rõ",
  u8"Nepoznato",
  u8"Tidak diketahui",
  u8"Tidak diketahui",
};

const char translationSceTypeProgressFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%s: %u of %u (%u new)",
  u8"%s: %u من %u (%u جديد)",
  u8"%s: %u от %u (%u нови)",
  u8"%s：%u / %u（新增 %u）",
  u8"%s：%u / %u（新增 %u）",
  u8"%s: %u z %u (%u nových)",
  u8"%s: %u af %u (%u nye)",
  u8"%s: %u van %u (%u nieuw)",
  u8"%s: %u/%u (%u uutta)",
  u8"%s : %u sur %u (%u nouveaux)",
  u8"%s: %u von %u (%u neu)",
  u8"%s: %u από %u (%u νέα)",
  u8"%s: %u / %u (%u új)",
  u8"%s: %u di %u (%u nuovi)",
  u8"%s: %u / %u (%u 新規)",
  u8"%s: %u / %u (%u 신규)",
  u8"%s: %u av %u (%u nye)",
  u8"%s: %u z %u (%u nowych)",
  u8"%s: %u de %u (%u novos)",
  u8"%s: %u de %u (%u novos)",
  u8"%s: %u din %u (%u noi)",
  u8"%s: %u из %u (%u новых)",
  u8"%s: %u de %u (%u nuevos)",
  u8"%s: %u de %u (%u nuevos)",
  u8"%s: %u av %u (%u nya)",
  u8"%s: %u จาก %u (%u ใหม่)",
  u8"%s: %u / %u (%u yeni)",
  u8"%s: %u з %u (%u нових)",
  u8"%s: %u / %u (%u mới)",
  u8"%s: %u od %u (%u novih)",
  u8"%s: %u dari %u (%u baru)",
  u8"%s: %u daripada %u (%u baharu)",
};

const char translationStatsSettings[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Stats Settings",
  u8"إعدادات الإحصاءات",
  u8"Настройки на статистиките",
  u8"统计设置",
  u8"統計設定",
  u8"Nastavení statistik",
  u8"Statistikindstillinger",
  u8"Statistiek-instellingen",
  u8"Tilastoasetukset",
  u8"Paramètres des statistiques",
  u8"Statistik-Einstellungen",
  u8"Ρυθμίσεις στατιστικών",
  u8"Statisztika beállításai",
  u8"Impostazioni statistiche",
  u8"統計設定",
  u8"통계 설정",
  u8"Statistikkinnstillinger",
  u8"Ustawienia statystyk",
  u8"Definições de estatísticas",
  u8"Configurações de estatísticas",
  u8"Setări statistici",
  u8"Настройки статистики",
  u8"Configuración de estadísticas",
  u8"Configuración de estadísticas",
  u8"Statistikinställningar",
  u8"การตั้งค่าสถิติ",
  u8"İstatistik Ayarları",
  u8"Налаштування статистики",
  u8"Cài đặt thống kê",
  u8"Postavke statistike",
  u8"Pengaturan statistik",
  u8"Tetapan Statistik",
};

const char translationSearchAchievements[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Search achievements...",
  u8"البحث عن الإنجازات...",
  u8"Търсене на постижения...",
  u8"搜索成就...",
  u8"搜尋成就...",
  u8"Hledat úspěchy...",
  u8"Søg præstationer...",
  u8"Prestaties zoeken...",
  u8"Hae saavutuksia...",
  u8"Rechercher des succès...",
  u8"Erfolge suchen...",
  u8"Αναζήτηση επιτευγμάτων...",
  u8"Teljesítmények keresése...",
  u8"Cerca obiettivi...",
  u8"実績を検索...",
  u8"업적 검색...",
  u8"Søk etter prestasjoner...",
  u8"Szukaj osiągnięć...",
  u8"Buscar conquistas...",
  u8"Buscar conquistas...",
  u8"Caută realizări...",
  u8"Поиск достижений...",
  u8"Buscar logros...",
  u8"Buscar logros...",
  u8"Sök prestationer...",
  u8"ค้นหาความสำเร็จ...",
  u8"Başarım ara...",
  u8"Пошук досягнень...",
  u8"Tìm kiếm thành tựu...",
  u8"Pretraži postignuća...",
  u8"Cari pencapaian...",
  u8"Cari pencapaian...",
};

const char translationSortGlobalPercent[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Sort: Global %",
  u8"الترتيب: النسبة العامة %",
  u8"Сортиране: Глобално %",
  u8"排序：全球 %",
  u8"排序：全球 %",
  u8"Řadit: Globální %",
  u8"Sortér: Global %",
  u8"Sorteren: Globaal %",
  u8"Lajittelu: Globaali %",
  u8"Tri : Mondial %",
  u8"Sortieren: Global %",
  u8"Ταξινόμηση: Καθολικό %",
  u8"Rendezés: Globális %",
  u8"Ordina: Globale %",
  u8"並び順: グローバル %",
  u8"정렬: 전역 %",
  u8"Sorter: Global %",
  u8"Sortuj: Globalny %",
  u8"Ordenar: Global %",
  u8"Ordenar: Global %",
  u8"Sortare: Global %",
  u8"Сортировка: глобальный %",
  u8"Ordenar: Global %",
  u8"Ordenar: Global %",
  u8"Sortera: Global %",
  u8"เรียง: ทั่วโลก %",
  u8"Sırala: Küresel %",
  u8"Сортування: Глобальний %",
  u8"Sắp xếp: Toàn cầu %",
  u8"Sortiraj: Globalno %",
  u8"Urutkan: Global %",
  u8"Isih: Global %",
};

const char translationSortSchemaOrder[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Sort: Schema Order",
  u8"الترتيب: ترتيب المخطط",
  u8"Сортиране: Ред на схемата",
  u8"排序：架构顺序",
  u8"排序：結構順序",
  u8"Řadit: Pořadí schématu",
  u8"Sortér: Skemarækkefølge",
  u8"Sorteren: Schemavolgorde",
  u8"Lajittelu: Skeemajärjestys",
  u8"Tri : Ordre du schéma",
  u8"Sortieren: Schema-Reihenfolge",
  u8"Ταξινόμηση: Σειρά σχήματος",
  u8"Rendezés: Séma sorrendje",
  u8"Ordina: Ordine schema",
  u8"並び順: スキーマ順",
  u8"정렬: 스키마 순서",
  u8"Sorter: Skjemaordre",
  u8"Sortuj: Kolejność schematu",
  u8"Ordenar: Ordem do esquema",
  u8"Ordenar: Ordem do esquema",
  u8"Sortare: Ordine schemă",
  u8"Сортировка: порядок схемы",
  u8"Ordenar: Orden del esquema",
  u8"Ordenar: Orden del esquema",
  u8"Sortera: Schemordning",
  u8"เรียง: ลำดับสคีมา",
  u8"Sırala: Şema Sırası",
  u8"Сортування: Порядок схеми",
  u8"Sắp xếp: Thứ tự lược đồ",
  u8"Sortiraj: Redoslijed sheme",
  u8"Urutkan: Urutan skema",
  u8"Isih: Susunan Skema",
};

const char translationSortAZ[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Sort: A-Z",
  u8"الترتيب: أ-ي",
  u8"Сортиране: А-Я",
  u8"排序：A-Z",
  u8"排序：A-Z",
  u8"Řadit: A-Z",
  u8"Sortér: A-Z",
  u8"Sorteren: A-Z",
  u8"Lajittelu: A-Ö",
  u8"Tri : A-Z",
  u8"Sortieren: A-Z",
  u8"Ταξινόμηση: Α-Ω",
  u8"Rendezés: A-Z",
  u8"Ordina: A-Z",
  u8"並び順: A-Z",
  u8"정렬: A-Z",
  u8"Sorter: A-Å",
  u8"Sortuj: A-Z",
  u8"Ordenar: A-Z",
  u8"Ordenar: A-Z",
  u8"Sortare: A-Z",
  u8"Сортировка: А-Я",
  u8"Ordenar: A-Z",
  u8"Ordenar: A-Z",
  u8"Sortera: A-Ö",
  u8"เรียง: A-Z",
  u8"Sırala: A-Z",
  u8"Сортування: А-Я",
  u8"Sắp xếp: A-Z",
  u8"Sortiraj: A-Ž",
  u8"Urutkan: A-Z",
  u8"Isih: A-Z",
};

const char translationBaseGame[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Base Game",
  u8"اللعبة الأساسية",
  u8"Основна игра",
  u8"基础游戏",
  u8"基礎遊戲",
  u8"Základní hra",
  u8"Basis-spil",
  u8"Basisgame",
  u8"Peruspeli",
  u8"Jeu de base",
  u8"Hauptspiel",
  u8"Βασικό παιχνίδι",
  u8"Alapjáték",
  u8"Gioco base",
  u8"ベースゲーム",
  u8"기본 게임",
  u8"Basis-spill",
  u8"Podstawowa gra",
  u8"Jogo base",
  u8"Jogo base",
  u8"Joc de bază",
  u8"Базовая игра",
  u8"Juego base",
  u8"Juego base",
  u8"Bas-spel",
  u8"เกมหลัก",
  u8"Temel Oyun",
  u8"Базова гра",
  u8"Trò chơi gốc",
  u8"Osnovna igra",
  u8"Game dasar",
  u8"Permainan Asas",
};

const char translationPendingInvite[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Pending invite",
  u8"دعوة معلقة",
  u8"Чакаща покана",
  u8"待处理的邀请",
  u8"待處理的邀請",
  u8"Čekající pozvánka",
  u8"Afventende invitation",
  u8"Openstaande uitnodiging",
  u8"Odottava kutsu",
  u8"Invitation en attente",
  u8"Ausstehende Einladung",
  u8"Εκκρεμής πρόσκληση",
  u8"Függőben lévő meghívó",
  u8"Invito in sospeso",
  u8"保留中の招待",
  u8"대기 중인 초대",
  u8"Ventende invitasjon",
  u8"Oczekujące zaproszenie",
  u8"Convite pendente",
  u8"Convite pendente",
  u8"Invitație în așteptare",
  u8"Ожидающее приглашение",
  u8"Invitación pendiente",
  u8"Invitación pendiente",
  u8"Väntande inbjudan",
  u8"คำเชิญที่รอดำเนินการ",
  u8"Bekleyen davet",
  u8"Очікуване запрошення",
  u8"Lời mời đang chờ",
  u8"Pozivnica na čekanju",
  u8"Undangan tertunda",
  u8"Jemputan tertunda",
};

const char translationRefresh[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Refresh",
  u8"تحديث",
  u8"Обновяване",
  u8"刷新",
  u8"重新整理",
  u8"Obnovit",
  u8"Opdater",
  u8"Vernieuwen",
  u8"Päivitä",
  u8"Actualiser",
  u8"Aktualisieren",
  u8"Ανανέωση",
  u8"Frissítés",
  u8"Aggiorna",
  u8"更新",
  u8"새로 고침",
  u8"Oppdater",
  u8"Odśwież",
  u8"Atualizar",
  u8"Atualizar",
  u8"Reîmprospătează",
  u8"Обновить",
  u8"Actualizar",
  u8"Actualizar",
  u8"Uppdatera",
  u8"รีเฟรช",
  u8"Yenile",
  u8"Оновити",
  u8"Làm mới",
  u8"Osvježi",
  u8"Segarkan",
  u8"Segar semula",
};

const char translationHdrStatusSdrOnly[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"SDR only",
  u8"SDR فقط",
  u8"Само SDR",
  u8"仅 SDR",
  u8"僅 SDR",
  u8"Pouze SDR",
  u8"Kun SDR",
  u8"Alleen SDR",
  u8"Vain SDR",
  u8"SDR uniquement",
  u8"Nur SDR",
  u8"Μόνο SDR",
  u8"Csak SDR",
  u8"Solo SDR",
  u8"SDRのみ",
  u8"SDR 전용",
  u8"Kun SDR",
  u8"Tylko SDR",
  u8"Somente SDR",
  u8"Somente SDR",
  u8"Doar SDR",
  u8"Только SDR",
  u8"Solo SDR",
  u8"Solo SDR",
  u8"Endast SDR",
  u8"SDR เท่านั้น",
  u8"Yalnızca SDR",
  u8"Лише SDR",
  u8"Chỉ SDR",
  u8"Samo SDR",
  u8"Hanya SDR",
  u8"SDR sahaja",
};

const char translationHdrStatusSuppressed[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"HDR suppressed",
  u8"HDR مكبوت",
  u8"HDR потиснат",
  u8"HDR 已抑制",
  u8"HDR 已抑制",
  u8"HDR potlačeno",
  u8"HDR undertrykt",
  u8"HDR onderdrukt",
  u8"HDR vaimennettu",
  u8"HDR supprimé",
  u8"HDR unterdrückt",
  u8"HDR καταργημένο",
  u8"HDR elnyomva",
  u8"HDR soppresso",
  u8"HDR抑制",
  u8"HDR 억제됨",
  u8"HDR undertrykt",
  u8"HDR wyłączony",
  u8"HDR suprimido",
  u8"HDR suprimido",
  u8"HDR suprimat",
  u8"HDR подавлен",
  u8"HDR suprimido",
  u8"HDR suprimido",
  u8"HDR undertryckt",
  u8"ระงับ HDR",
  u8"HDR bastırıldı",
  u8"HDR придушено",
  u8"HDR bị chặn",
  u8"HDR potisnut",
  u8"HDR ditekan",
  u8"HDR ditindas",
};

const char translationHdrStatusWcgNoHdr[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"WCG (no HDR)",
  u8"WCG (بدون HDR)",
  u8"WCG (без HDR)",
  u8"WCG（无 HDR）",
  u8"WCG（無 HDR）",
  u8"WCG (bez HDR)",
  u8"WCG (ingen HDR)",
  u8"WCG (geen HDR)",
  u8"WCG (ei HDR)",
  u8"WCG (sans HDR)",
  u8"WCG (kein HDR)",
  u8"WCG (χωρίς HDR)",
  u8"WCG (nincs HDR)",
  u8"WCG (nessun HDR)",
  u8"WCG (HDRなし)",
  u8"WCG (HDR 없음)",
  u8"WCG (ingen HDR)",
  u8"WCG (brak HDR)",
  u8"WCG (sem HDR)",
  u8"WCG (sem HDR)",
  u8"WCG (fără HDR)",
  u8"WCG (без HDR)",
  u8"WCG (sin HDR)",
  u8"WCG (sin HDR)",
  u8"WCG (ingen HDR)",
  u8"WCG (ไม่มี HDR)",
  u8"WCG (HDR yok)",
  u8"WCG (без HDR)",
  u8"WCG (không HDR)",
  u8"WCG (bez HDR)",
  u8"WCG (tanpa HDR)",
  u8"WCG (tiada HDR)",
};

const char translationHdrStatusOn[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"HDR ON",
  u8"HDR مفعّل",
  u8"HDR ВКЛ",
  u8"HDR 开启",
  u8"HDR 開啟",
  u8"HDR ZAPNUTO",
  u8"HDR TIL",
  u8"HDR AAN",
  u8"HDR PÄÄLLÄ",
  u8"HDR ACTIVÉ",
  u8"HDR AN",
  u8"HDR ΕΝΕΡΓΟ",
  u8"HDR BE",
  u8"HDR ATTIVO",
  u8"HDR オン",
  u8"HDR 켜짐",
  u8"HDR PÅ",
  u8"HDR WŁ.",
  u8"HDR ATIVADO",
  u8"HDR ATIVADO",
  u8"HDR ACTIVAT",
  u8"HDR ВКЛ.",
  u8"HDR ACTIVADO",
  u8"HDR ACTIVADO",
  u8"HDR PÅ",
  u8"HDR เปิด",
  u8"HDR AÇIK",
  u8"HDR УВІМК",
  u8"HDR BẬT",
  u8"HDR UKLJUČEN",
  u8"HDR AKTIF",
  u8"HDR AKTIF",
};

const char translationHdrStatusOffSupported[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"HDR OFF (supported)",
  u8"HDR معطّل (مدعوم)",
  u8"HDR ИЗКЛ (поддържа се)",
  u8"HDR 关闭（支持）",
  u8"HDR 關閉（支援）",
  u8"HDR VYPNUTO (podporováno)",
  u8"HDR FRA (understøttet)",
  u8"HDR UIT (ondersteund)",
  u8"HDR POIS (tuettu)",
  u8"HDR DÉSACTIVÉ (pris en charge)",
  u8"HDR AUS (unterstützt)",
  u8"HDR ΑΝΕΝΕΡΓΟ (υποστηρίζεται)",
  u8"HDR KI (támogatott)",
  u8"HDR DISATTIVO (supportato)",
  u8"HDR オフ (対応)",
  u8"HDR 꺼짐 (지원됨)",
  u8"HDR AV (støttet)",
  u8"HDR WYŁ. (obsługiwany)",
  u8"HDR DESATIVADO (compatível)",
  u8"HDR DESATIVADO (compatível)",
  u8"HDR DEZACTIVAT (acceptat)",
  u8"HDR ВЫКЛ. (поддерживается)",
  u8"HDR DESACTIVADO (compatible)",
  u8"HDR DESACTIVADO (compatible)",
  u8"HDR AV (stöds)",
  u8"HDR ปิด (รองรับ)",
  u8"HDR KAPALI (destekleniyor)",
  u8"HDR ВИМК (підтримується)",
  u8"HDR TẮT (được hỗ trợ)",
  u8"HDR ISKLJUČEN (podržan)",
  u8"HDR NONAKTIF (didukung)",
  u8"HDR TIDAK AKTIF (disokong)",
};

const char translationNitsFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%d nits",
  u8"%d شدة",
  u8"%d нита",
  u8"%d 尼特",
  u8"%d 尼特",
  u8"%d nits",
  u8"%d nits",
  u8"%d nits",
  u8"%d nits",
  u8"%d nits",
  u8"%d nits",
  u8"%d nits",
  u8"%d nit",
  u8"%d nit",
  u8"%d nits",
  u8"%d 니트",
  u8"%d nits",
  u8"%d nitów",
  u8"%d nits",
  u8"%d nits",
  u8"%d nits",
  u8"%d нит",
  u8"%d nits",
  u8"%d nits",
  u8"%d nits",
  u8"%d nits",
  u8"%d nit",
  u8"%d ніт",
  u8"%d nit",
  u8"%d nita",
  u8"%d nit",
  u8"%d nits",
};

const char translationSeriesFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Series %d - %s",
  u8"السلسلة %d - %s",
  u8"Серия %d - %s",
  u8"系列 %d - %s",
  u8"系列 %d - %s",
  u8"Série %d - %s",
  u8"Serie %d - %s",
  u8"Serie %d - %s",
  u8"Sarja %d - %s",
  u8"Série %d - %s",
  u8"Serie %d - %s",
  u8"Σειρά %d - %s",
  u8"Sorozat %d - %s",
  u8"Serie %d - %s",
  u8"シリーズ %d - %s",
  u8"시리즈 %d - %s",
  u8"Serie %d - %s",
  u8"Seria %d - %s",
  u8"Série %d - %s",
  u8"Série %d - %s",
  u8"Seria %d - %s",
  u8"Серия %d - %s",
  u8"Serie %d - %s",
  u8"Serie %d - %s",
  u8"Serie %d - %s",
  u8"ซีรีส์ %d - %s",
  u8"Seri %d - %s",
  u8"Серія %d - %s",
  u8"Bộ %d - %s",
  u8"Serija %d - %s",
  u8"Seri %d - %s",
  u8"Siri %d - %s",
};

const char translationSeriesNumberFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Series %d",
  u8"السلسلة %d",
  u8"Серия %d",
  u8"系列 %d",
  u8"系列 %d",
  u8"Série %d",
  u8"Serie %d",
  u8"Serie %d",
  u8"Sarja %d",
  u8"Série %d",
  u8"Serie %d",
  u8"Σειρά %d",
  u8"Sorozat %d",
  u8"Serie %d",
  u8"シリーズ %d",
  u8"시리즈 %d",
  u8"Serie %d",
  u8"Seria %d",
  u8"Série %d",
  u8"Série %d",
  u8"Seria %d",
  u8"Серия %d",
  u8"Serie %d",
  u8"Serie %d",
  u8"Serie %d",
  u8"ซีรีส์ %d",
  u8"Seri %d",
  u8"Серія %d",
  u8"Bộ %d",
  u8"Serija %d",
  u8"Seri %d",
  u8"Siri %d",
};

const char translationAutoJoinRequestFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Auto join request from %s\nLobby: %llu",
  u8"طلب انضمام تلقائي من %s\nاللوبي: %llu",
  u8"Автоматична заявка за присъединяване от %s\nЛоби: %llu",
  u8"来自 %s 的自动加入请求\n大厅：%llu",
  u8"來自 %s 的自動加入要求\n大廳：%llu",
  u8"Automatická žádost o připojení od %s\nLobby: %llu",
  u8"Automatisk deltagelsesanmodning fra %s\nLobby: %llu",
  u8"Automatisch deelnameverzoek van %s\nLobby: %llu",
  u8"Automaattinen liittymispyyntö käyttäjältä %s\nLobby: %llu",
  u8"Demande d’adhésion automatique de %s\nSalon : %llu",
  u8"Automatische Beitrittsanfrage von %s\nLobby: %llu",
  u8"Αυτόματο αίτημα συμμετοχής από %s\nLobby: %llu",
  u8"Automatikus csatlakozási kérés: %s\nLobby: %llu",
  u8"Richiesta di accesso automatica da %s\nLobby: %llu",
  u8"%s からの自動参加リクエスト\nロビー: %llu",
  u8"%s님의 자동 참가 요청\n로비: %llu",
  u8"Automatisk forespørsel om å bli med fra %s\nLobby: %llu",
  u8"Automatyczna prośba o dołączenie od %s\nLobby: %llu",
  u8"Pedido automática de entrada de %s\nLobby: %llu",
  u8"Solicitação automática de entrada de %s\nLobby: %llu",
  u8"Cerere automată de alăturare de la %s\nLobby: %llu",
  u8"Автозапрос на присоединение от %s\nЛобби: %llu",
  u8"Solicitud de unión automática de %s\nSala: %llu",
  u8"Solicitud de unión automática de %s\nSala: %llu",
  u8"Automatisk förfrågan om att gå med från %s\nLobby: %llu",
  u8"คำขอเข้าร่วมอัตโนมัติจาก %s\nล็อบบี้: %llu",
  u8"%s tarafından otomatik katılma isteği\nLobi: %llu",
  u8"Автоматичний запит на приєднання від %s\nЛобі: %llu",
  u8"Yêu cầu tham gia tự động từ %s\nSảnh: %llu",
  u8"Automatski zahtjev za pridruživanje od %s\nLobi: %llu",
  u8"Permintaan bergabung otomatis dari %s\nLobi: %llu",
  u8"Permintaan sertai automatik daripada %s\nLobi: %llu",
};

const char translationJoinRequestResultFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Your join request was %s by %s\nLobby: %llu",
  u8"تم %s طلب الانضمام الخاص بك بواسطة %s\nاللوبي: %llu",
  u8"Вашата заявка за присъединяване беше %s от %s\nЛоби: %llu",
  u8"您的加入请求已被%s（%s）\n大厅：%llu",
  u8"您的加入要求已被%s（%s）\n大廳：%llu",
  u8"Tvoje žádost o připojení byla %s od %s\nLobby: %llu",
  u8"Din deltagelsesanmodning blev %s af %s\nLobby: %llu",
  u8"Je deelnameverzoek was %s door %s\nLobby: %llu",
  u8"Liittymispyyntösi %s käyttäjältä %s\nLobby: %llu",
  u8"Votre demande d’adhésion a été %s par %s\nSalon : %llu",
  u8"Deine Beitrittsanfrage wurde von %s %s\nLobby: %llu",
  u8"Το αίτημα συμμετοχής σας ήταν %s από %s\nLobby: %llu",
  u8"A csatlakozási kérelmedet %s: %s\nLobby: %llu",
  u8"La tua richiesta di accesso è stata %s da %s\nLobby: %llu",
  u8"あなたの参加リクエストは %s されました (%s)\nロビー: %llu",
  u8"참가 요청이 %s되었습니다: %s\n로비: %llu",
  u8"Forespørselen din om å bli med ble %s av %s\nLobby: %llu",
  u8"Twoja prośba o dołączenie została %s przez %s\nLobby: %llu",
  u8"Sua pedido de entrada foi %s por %s\nLobby: %llu",
  u8"Sua solicitação de entrada foi %s por %s\nLobby: %llu",
  u8"Cererea ta de alăturare a fost %s de către %s\nLobby: %llu",
  u8"Ваш запрос на присоединение: %s — %s\nЛобби: %llu",
  u8"Tu solicitud de unión fue %s por %s\nSala: %llu",
  u8"Tu solicitud de unión fue %s por %s\nSala: %llu",
  u8"Din förfrågan om att gå med blev %s av %s\nLobby: %llu",
  u8"คำขอเข้าร่วมของคุณถูก %s โดย %s\nล็อบบี้: %llu",
  u8"Katılma isteğiniz %s — %s\nLobi: %llu",
  u8"Ваш запит на приєднання було %s від %s\nЛобі: %llu",
  u8"Kết quả yêu cầu tham gia của bạn: %s (bởi %s)\nSảnh: %llu",
  u8"Vaš zahtjev za pridruživanje je %s od %s\nLobi: %llu",
  u8"Permintaan bergabung Anda %s oleh %s\nLobi: %llu",
  u8"Permintaan sertai anda %s oleh %s\nLobi: %llu",
};

const char translationJoinRequestAccepted[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"accepted",
  u8"قبول",
  u8"приета",
  u8"接受",
  u8"接受",
  u8"přijata",
  u8"accepteret",
  u8"geaccepteerd",
  u8"hyväksyttiin",
  u8"acceptée",
  u8"angenommen",
  u8"αποδεκτό",
  u8"elfogadva",
  u8"accettata",
  u8"承諾",
  u8"수락",
  u8"godtatt",
  u8"zaakceptowana",
  u8"aceita",
  u8"aceita",
  u8"acceptată",
  u8"принят",
  u8"aceptada",
  u8"aceptada",
  u8"accepterad",
  u8"ยอมรับ",
  u8"kabul edildi",
  u8"прийнято",
  u8"chấp nhận",
  u8"prihvaćen",
  u8"diterima",
  u8"diterima",
};

const char translationJoinRequestDenied[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"denied",
  u8"رفض",
  u8"отхвърлена",
  u8"拒绝",
  u8"拒絕",
  u8"odmítnuta",
  u8"afvist",
  u8"geweigerd",
  u8"hylättiin",
  u8"refusée",
  u8"abgelehnt",
  u8"απορριφθέν",
  u8"elutasítva",
  u8"rifiutata",
  u8"拒否",
  u8"거부",
  u8"avslått",
  u8"odrzucona",
  u8"recusada",
  u8"recusada",
  u8"respinsă",
  u8"отклонён",
  u8"rechazada",
  u8"rechazada",
  u8"nekad",
  u8"ปฏิเสธ",
  u8"reddedildi",
  u8"відхилено",
  u8"từ chối",
  u8"odbijen",
  u8"ditolak",
  u8"ditolak",
};

const char translationRemovedFromLobbyFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"You were removed from lobby by %s\nLobby: %llu",
  u8"تمت إزالتك من اللوبي بواسطة %s\nاللوبي: %llu",
  u8"Бяхте премахнати от лобито от %s\nЛоби: %llu",
  u8"您已被 %s 移出大厅\n大厅：%llu",
  u8"您已被 %s 移出大廳\n大廳：%llu",
  u8"Byl jsi odstraněn z lobby uživatelem %s\nLobby: %llu",
  u8"Du blev fjernet fra lobbyen af %s\nLobby: %llu",
  u8"Je bent door %s uit de lobby verwijderd\nLobby: %llu",
  u8"Käyttäjä %s poisti sinut lobbista\nLobby: %llu",
  u8"Vous avez été retiré du salon par %s\nSalon : %llu",
  u8"Du wurdest von %s aus der Lobby entfernt\nLobby: %llu",
  u8"Αφαιρεθήκατε από το lobby από %s\nLobby: %llu",
  u8"Eltávolítottak a lobbyból: %s\nLobby: %llu",
  u8"Sei stato rimosso dalla lobby da %s\nLobby: %llu",
  u8"%s によりロビーから削除されました\nロビー: %llu",
  u8"%s님이 로비에서 제거했습니다\n로비: %llu",
  u8"Du ble fjernet fra lobbyen av %s\nLobby: %llu",
  u8"Zostałeś usunięty z lobby przez %s\nLobby: %llu",
  u8"Você foi removido do lobby por %s\nLobby: %llu",
  u8"Você foi removido do lobby por %s\nLobby: %llu",
  u8"Ai fost eliminat din lobby de %s\nLobby: %llu",
  u8"Вы были исключены из лобби пользователем %s\nЛобби: %llu",
  u8"Fuiste expulsado de la sala por %s\nSala: %llu",
  u8"Fuiste expulsado de la sala por %s\nSala: %llu",
  u8"Du togs bort från lobbyn av %s\nLobby: %llu",
  u8"คุณถูก %s ลบออกจากล็อบบี้\nล็อบบี้: %llu",
  u8"%s tarafından lobiden çıkarıldınız\nLobi: %llu",
  u8"Вас вилучено з лобі користувачем %s\nЛобі: %llu",
  u8"Bạn đã bị %s xóa khỏi sảnh\nSảnh: %llu",
  u8"Uklonjeni ste iz lobija od strane %s\nLobi: %llu",
  u8"Anda dihapus dari lobi oleh %s\nLobi: %llu",
  u8"Anda dikeluarkan daripada lobi oleh %s\nLobi: %llu",
};

const char translationInvitedToLobbyFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%s invited you to join their lobby",
  u8"دعاك %s إلى لوبيه",
  u8"%s ви покани в своето лоби",
  u8"%s 邀请您加入其大厅",
  u8"%s 邀請您加入其大廳",
  u8"%s tě pozval do své lobby",
  u8"%s inviterede dig til at deltage i deres lobby",
  u8"%s heeft je uitgenodigd voor zijn lobby",
  u8"%s kutsui sinut heidän lobbiinsa",
  u8"%s vous a invité à rejoindre son salon",
  u8"%s hat dich in seine Lobby eingeladen",
  u8"Ο χρήστης %s σας προσκάλεσε στο lobby του",
  u8"%s meghívott a lobbyjába",
  u8"%s ti ha invitato nella sua lobby",
  u8"%s があなたをロビーに招待しました",
  u8"%s님이 로비에 초대했습니다",
  u8"%s inviterte deg til lobbyen sin",
  u8"%s zaprosił cię do swojego lobby",
  u8"%s convidou você para entrar no lobby dele",
  u8"%s convidou você para entrar no lobby dele",
  u8"%s te-a invitat în lobby-ul său",
  u8"%s приглашает вас в своё лобби",
  u8"%s te invitó a unirte a su sala",
  u8"%s te invitó a unirte a su sala",
  u8"%s bjöd in dig att gå med i deras lobby",
  u8"%s เชิญคุณเข้าร่วมล็อบบี้",
  u8"%s sizi lobisine katılmaya davet etti",
  u8"%s запрошує вас до свого лобі",
  u8"%s đã mời bạn vào sảnh của họ",
  u8"%s vas je pozvao u svoj lobi",
  u8"%s mengundang Anda ke lobinya",
  u8"%s menjemput anda untuk menyertai lobi mereka",
};

const char translationInvitedToGameFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%s invited you to join their game",
  u8"دعاك %s إلى لعبته",
  u8"%s ви покани в своята игра",
  u8"%s 邀请您加入其游戏",
  u8"%s 邀請您加入其遊戲",
  u8"%s tě pozval do své hry",
  u8"%s inviterede dig til at deltage i deres spil",
  u8"%s heeft je uitgenodigd voor zijn game",
  u8"%s kutsui sinut heidän peliinsä",
  u8"%s vous a invité à rejoindre sa partie",
  u8"%s hat dich in sein Spiel eingeladen",
  u8"Ο χρήστης %s σας προσκάλεσε στο παιχνίδι του",
  u8"%s meghívott a játékába",
  u8"%s ti ha invitato nel suo gioco",
  u8"%s があなたをゲームに招待しました",
  u8"%s님이 게임에 초대했습니다",
  u8"%s inviterte deg til spillet sitt",
  u8"%s zaprosił cię do swojej gry",
  u8"%s convidou você para entrar no jogo dele",
  u8"%s convidou você para entrar no jogo dele",
  u8"%s te-a invitat în jocul său",
  u8"%s приглашает вас в свою игру",
  u8"%s te invitó a unirte a su juego",
  u8"%s te invitó a unirte a su juego",
  u8"%s bjöd in dig att gå med i deras spel",
  u8"%s เชิญคุณเข้าร่วมเกม",
  u8"%s sizi oyununa katılmaya davet etti",
  u8"%s запрошує вас до своєї гри",
  u8"%s đã mời bạn vào trò chơi của họ",
  u8"%s vas je pozvao u svoju igru",
  u8"%s mengundang Anda ke gamenya",
  u8"%s menjemput anda untuk menyertai permainan mereka",
};

const char translationIsInLobbyFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%s is in a lobby",
  u8"%s في لوبي",
  u8"%s е в лоби",
  u8"%s 在大厅中",
  u8"%s 在大廳中",
  u8"%s je v lobby",
  u8"%s er i en lobby",
  u8"%s is in een lobby",
  u8"%s on lobbissa",
  u8"%s est dans un salon",
  u8"%s ist in einer Lobby",
  u8"Ο χρήστης %s βρίσκεται σε lobby",
  u8"%s egy lobbyban van",
  u8"%s è in una lobby",
  u8"%s はロビー内にいます",
  u8"%s님이 로비에 있습니다",
  u8"%s er i en lobby",
  u8"%s jest w lobby",
  u8"%s está em um lobby",
  u8"%s está em um lobby",
  u8"%s este într-un lobby",
  u8"%s находится в лобби",
  u8"%s está en una sala",
  u8"%s está en una sala",
  u8"%s är i en lobby",
  u8"%s อยู่ในล็อบบี้",
  u8"%s bir lobide",
  u8"%s перебуває в лобі",
  u8"%s đang ở trong một sảnh",
  u8"%s je u lobiju",
  u8"%s berada di lobi",
  u8"%s sedang berada dalam lobi",
};

const char translationLobbyCreatedFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Lobby created (%llu)",
  u8"تم إنشاء اللوبي (%llu)",
  u8"Лобито е създадено (%llu)",
  u8"已创建大厅（%llu）",
  u8"已建立大廳（%llu）",
  u8"Lobby vytvořeno (%llu)",
  u8"Lobby oprettet (%llu)",
  u8"Lobby gemaakt (%llu)",
  u8"Lobbi luotu (%llu)",
  u8"Salon créé (%llu)",
  u8"Lobby erstellt (%llu)",
  u8"Το lobby δημιουργήθηκε (%llu)",
  u8"Lobby létrehozva (%llu)",
  u8"Lobby creata (%llu)",
  u8"ロビーが作成されました (%llu)",
  u8"로비가 생성되었습니다 (%llu)",
  u8"Lobby opprettet (%llu)",
  u8"Utworzono lobby (%llu)",
  u8"Lobby criado (%llu)",
  u8"Lobby criado (%llu)",
  u8"Lobby creat (%llu)",
  u8"Лобби создано (%llu)",
  u8"Sala creada (%llu)",
  u8"Sala creada (%llu)",
  u8"Lobby skapad (%llu)",
  u8"สร้างล็อบบี้แล้ว (%llu)",
  u8"Lobi oluşturuldu (%llu)",
  u8"Лобі створено (%llu)",
  u8"Đã tạo sảnh (%llu)",
  u8"Lobi stvoren (%llu)",
  u8"Lobi dibuat (%llu)",
  u8"Lobi dicipta (%llu)",
};

const char translationLobbyClosed[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Lobby closed",
  u8"تم إغلاق اللوبي",
  u8"Лобито е затворено",
  u8"大厅已关闭",
  u8"大廳已關閉",
  u8"Lobby uzavřeno",
  u8"Lobby lukket",
  u8"Lobby gesloten",
  u8"Lobbi suljettu",
  u8"Salon fermé",
  u8"Lobby geschlossen",
  u8"Το lobby έκλεισε",
  u8"Lobby bezárva",
  u8"Lobby chiusa",
  u8"ロビーが閉じられました",
  u8"로비가 닫혔습니다",
  u8"Lobby lukket",
  u8"Lobby zamknięte",
  u8"Lobby fechado",
  u8"Lobby fechado",
  u8"Lobby închis",
  u8"Лобби закрыто",
  u8"Sala cerrada",
  u8"Sala cerrada",
  u8"Lobby stängd",
  u8"ล็อบบี้ถูกปิด",
  u8"Lobi kapatıldı",
  u8"Лобі закрито",
  u8"Sảnh đã đóng",
  u8"Lobi zatvoren",
  u8"Lobi ditutup",
  u8"Lobi ditutup",
};

const char translationGameServerStarted[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Game server started",
  u8"تم تشغيل خادم اللعبة",
  u8"Игровият сървър е стартиран",
  u8"游戏服务器已启动",
  u8"遊戲伺服器已啟動",
  u8"Herní server spuštěn",
  u8"Spilserver startet",
  u8"Gameserver gestart",
  u8"Pelipalvelin käynnistetty",
  u8"Serveur de jeu démarré",
  u8"Spielserver gestartet",
  u8"Ο διακομιστής παιχνιδιού ξεκίνησε",
  u8"Játékszerver elindítva",
  u8"Server di gioco avviato",
  u8"ゲームサーバーが開始されました",
  u8"게임 서버가 시작되었습니다",
  u8"Spillserver startet",
  u8"Uruchomiono serwer gry",
  u8"Servidor de jogo iniciado",
  u8"Servidor de jogo iniciado",
  u8"Server de joc pornit",
  u8"Игровой сервер запущен",
  u8"Servidor de juego iniciado",
  u8"Servidor de juego iniciado",
  u8"Spelserver startad",
  u8"เซิร์ฟเวอร์เกมเริ่มทำงานแล้ว",
  u8"Oyun sunucusu başlatıldı",
  u8"Ігровий сервер запущено",
  u8"Máy chủ trò chơi đã khởi động",
  u8"Poslužitelj igre pokrenut",
  u8"Server game dimulai",
  u8"Pelayan permainan dimulakan",
};

const char translationGameServerStopped[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Game server stopped",
  u8"تم إيقاف خادم اللعبة",
  u8"Игровият сървър е спрян",
  u8"游戏服务器已停止",
  u8"遊戲伺服器已停止",
  u8"Herní server zastaven",
  u8"Spilserver stoppet",
  u8"Gameserver gestopt",
  u8"Pelipalvelin pysäytetty",
  u8"Serveur de jeu arrêté",
  u8"Spielserver gestoppt",
  u8"Ο διακομιστής παιχνιδιού σταμάτησε",
  u8"Játékszerver leállítva",
  u8"Server di gioco fermato",
  u8"ゲームサーバーが停止しました",
  u8"게임 서버가 중지되었습니다",
  u8"Spillserver stoppet",
  u8"Zatrzymano serwer gry",
  u8"Servidor de jogo parado",
  u8"Servidor de jogo parado",
  u8"Server de joc oprit",
  u8"Игровой сервер остановлен",
  u8"Servidor de juego detenido",
  u8"Servidor de juego detenido",
  u8"Spelserver stoppad",
  u8"เซิร์ฟเวอร์เกมหยุดทำงานแล้ว",
  u8"Oyun sunucusu durduruldu",
  u8"Ігровий сервер зупинено",
  u8"Máy chủ trò chơi đã dừng",
  u8"Poslužitelj igre zaustavljen",
  u8"Server game dihentikan",
  u8"Pelayan permainan dihentikan",
};

const char translationAchievementGroupNativeFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Native sets (%zu groups, %zu assigned)",
  u8"مجموعات مدمجة (%zu مجموعات، %zu معيّنة)",
  u8"Вградени набори (%zu групи, %zu присвоени)",
  u8"原生成就组（%zu 个分组，已分配 %zu 个）",
  u8"原生成就群組（%zu 個群組，已分配 %zu 個）",
  u8"Nativní sady (%zu skupin, %zu přiřazeno)",
  u8"Native sæt (%zu grupper, %zu tildelt)",
  u8"Eigen sets (%zu groepen, %zu toegewezen)",
  u8"Natiivit sarjat (%zu ryhmää, %zu määritetty)",
  u8"Ensembles natifs (%zu groupes, %zu attribués)",
  u8"Native Sets (%zu Gruppen, %zu zugeordnet)",
  u8"Ενσωματωμένα σύνολα (%zu ομάδες, %zu αντιστοιχισμένα)",
  u8"Beépített készletek (%zu csoport, %zu hozzárendelve)",
  u8"Set nativi (%zu gruppi, %zu assegnati)",
  u8"ネイティブセット (%zu グループ、%zu 割り当て)",
  u8"네이티브 세트 (%zu개 그룹, %zu개 할당)",
  u8"Innebygde sett (%zu grupper, %zu tilordnet)",
  u8"Zestawy natywne (%zu grup, %zu przypisanych)",
  u8"Conjuntos nativos (%zu grupos, %zu atribuídos)",
  u8"Conjuntos nativos (%zu grupos, %zu atribuídos)",
  u8"Seturi native (%zu grupuri, %zu atribuite)",
  u8"Собственные наборы (%zu групп, %zu назначено)",
  u8"Conjuntos nativos (%zu grupos, %zu asignados)",
  u8"Conjuntos nativos (%zu grupos, %zu asignados)",
  u8"Inbyggda set (%zu grupper, %zu tilldelade)",
  u8"ชุดเนทีฟ (%zu กลุ่ม, %zu กำหนด)",
  u8"Yerel kümeler (%zu grup, %zu atanmış)",
  u8"Вбудовані набори (%zu груп, %zu призначено)",
  u8"Bộ gốc (%zu nhóm, %zu được gán)",
  u8"Izvorni skupovi (%zu grupa, %zu dodijeljeno)",
  u8"Set asli (%zu grup, %zu ditetapkan)",
  u8"Set asli (%zu kumpulan, %zu ditetapkan)",
};

const char translationAchievementGroupSteamHuntersFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"SteamHunters (%zu groups, %zu assigned)",
  u8"SteamHunters (%zu مجموعات، %zu معيّنة)",
  u8"SteamHunters (%zu групи, %zu присвоени)",
  u8"SteamHunters（%zu 个分组，已分配 %zu 个）",
  u8"SteamHunters（%zu 個群組，已分配 %zu 個）",
  u8"SteamHunters (%zu skupin, %zu přiřazeno)",
  u8"SteamHunters (%zu grupper, %zu tildelt)",
  u8"SteamHunters (%zu groepen, %zu toegewezen)",
  u8"SteamHunters (%zu ryhmää, %zu määritetty)",
  u8"SteamHunters (%zu groupes, %zu attribués)",
  u8"SteamHunters (%zu Gruppen, %zu zugeordnet)",
  u8"SteamHunters (%zu ομάδες, %zu αντιστοιχισμένα)",
  u8"SteamHunters (%zu csoport, %zu hozzárendelve)",
  u8"SteamHunters (%zu gruppi, %zu assegnati)",
  u8"SteamHunters (%zu グループ、%zu 割り当て)",
  u8"SteamHunters (%zu개 그룹, %zu개 할당)",
  u8"SteamHunters (%zu grupper, %zu tilordnet)",
  u8"SteamHunters (%zu grup, %zu przypisanych)",
  u8"SteamHunters (%zu grupos, %zu atribuídos)",
  u8"SteamHunters (%zu grupos, %zu atribuídos)",
  u8"SteamHunters (%zu grupuri, %zu atribuite)",
  u8"SteamHunters (%zu групп, %zu назначено)",
  u8"SteamHunters (%zu grupos, %zu asignados)",
  u8"SteamHunters (%zu grupos, %zu asignados)",
  u8"SteamHunters (%zu grupper, %zu tilldelade)",
  u8"SteamHunters (%zu กลุ่ม, %zu กำหนด)",
  u8"SteamHunters (%zu grup, %zu atanmış)",
  u8"SteamHunters (%zu груп, %zu призначено)",
  u8"SteamHunters (%zu nhóm, %zu được gán)",
  u8"SteamHunters (%zu grupa, %zu dodijeljeno)",
  u8"SteamHunters (%zu grup, %zu ditetapkan)",
  u8"SteamHunters (%zu kumpulan, %zu ditetapkan)",
};

const char translationGroupSource[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"Group source",
  u8"مصدر المجموعات",
  u8"Източник на групите",
  u8"分组来源",
  u8"群組來源",
  u8"Zdroj skupin",
  u8"Gruppekilde",
  u8"Groepsbron",
  u8"Ryhmälähde",
  u8"Source des groupes",
  u8"Gruppenquelle",
  u8"Πηγή ομάδων",
  u8"Csoportforrás",
  u8"Origine gruppi",
  u8"グループのソース",
  u8"그룹 소스",
  u8"Gruppekilde",
  u8"Źródło grup",
  u8"Origem dos grupos",
  u8"Origem dos grupos",
  u8"Sursă grupuri",
  u8"Источник групп",
  u8"Origen de grupos",
  u8"Origen de grupos",
  u8"Gruppkälla",
  u8"แหล่งที่มาของกลุ่ม",
  u8"Grup kaynağı",
  u8"Джерело груп",
  u8"Nguồn nhóm",
  u8"Izvor grupa",
  u8"Sumber grup",
  u8"Sumber kumpulan",
};

const char translationSceAssetsReadyFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"SCE assets ready: %u downloaded, %u already cached (%u total)",
  u8"أصول SCE جاهزة: %u منزّلة، %u موجودة بالفعل في ذاكرة التخزين المؤقت (%u إجمالاً)",
  u8"SCE активите са готови: %u изтеглени, %u вече в кеша (%u общо)",
  u8"SCE 资源已就绪：已下载 %u，已缓存 %u（共 %u）",
  u8"SCE 資源已就緒：已下載 %u，已快取 %u（共 %u）",
  u8"SCE obsah připraven: %u staženo, %u již v mezipaměti (celkem %u)",
  u8"SCE-aktiver klar: %u downloadet, %u allerede cachelagret (%u i alt)",
  u8"SCE-assets gereed: %u gedownload, %u al in cache (%u totaal)",
  u8"SCE-sisällöt valmiit: %u ladattu, %u jo välimuistissa (yhteensä %u)",
  u8"Ressources SCE prêtes : %u téléchargées, %u déjà en cache (%u au total)",
  u8"SCE-Inhalte bereit: %u heruntergeladen, %u bereits im Cache (%u gesamt)",
  u8"Πόροι SCE έτοιμοι: %u ληφθέντα, %u ήδη σε προσωρινή μνήμη (%u σύνολο)",
  u8"SCE erőforrások készen: %u letöltve, %u már gyorsítótárban (%u összesen)",
  u8"Risorse SCE pronte: %u scaricate, %u già in cache (%u totali)",
  u8"SCEアセットの準備完了: %u ダウンロード済み、%u キャッシュ済み (合計 %u)",
  u8"SCE 에셋 준비 완료: %u 다운로드됨, %u 이미 캐시됨 (총 %u)",
  u8"SCE-ressurser klare: %u lastet ned, %u allerede mellomlagret (%u totalt)",
  u8"Zasoby SCE gotowe: %u pobranych, %u już w pamięci podręcznej (łącznie %u)",
  u8"Recursos SCE prontos: %u transferidos, %u já em cache (%u no total)",
  u8"Recursos SCE prontos: %u baixados, %u já em cache (%u no total)",
  u8"Resurse SCE gata: %u descărcate, %u deja în cache (%u total)",
  u8"Ресурсы SCE готовы: загружено %u, уже в кэше %u (всего %u)",
  u8"Recursos SCE listos: %u descargados, %u ya en caché (%u en total)",
  u8"Recursos SCE listos: %u descargados, %u ya en caché (%u en total)",
  u8"SCE-tillgångar klara: %u nedladdade, %u redan cachade (%u totalt)",
  u8"แอสเซ็ต SCE พร้อมแล้ว: ดาวน์โหลด %u, แคชแล้ว %u (รวม %u)",
  u8"SCE varlıkları hazır: %u indirildi, %u zaten önbellekte (toplam %u)",
  u8"Ресурси SCE готові: %u завантажено, %u вже в кеші (%u загалом)",
  u8"Tài nguyên SCE sẵn sàng: %u đã tải, %u đã có trong bộ nhớ đệm (%u tổng)",
  u8"SCE resursi spremni: %u preuzeto, %u već u predmemoriji (ukupno %u)",
  u8"Aset SCE siap: %u diunduh, %u sudah di cache (%u total)",
  u8"Aset SCE sedia: %u dimuat turun, %u sudah dicache (%u jumlah)",
};

const char translationLobbySummaryFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s（%d/%d）%s",
  u8"%s（%d/%d）%s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
  u8"%s (%d/%d) %s",
};

const char translationPlayingSummaryFormat[TRANSLATION_NUMBER_OF_LANGUAGES][TRANSLATION_BUFFER_SIZE] = {
  u8"%s  (ID: %llu)  playing AppID %u",
  u8"%s  (المعرف: %llu)  يلعب AppID %u",
  u8"%s  (ID: %llu)  играе AppID %u",
  u8"%s（ID：%llu）正在玩 AppID %u",
  u8"%s（ID：%llu）正在玩 AppID %u",
  u8"%s  (ID: %llu)  hraje AppID %u",
  u8"%s  (ID: %llu)  spiller AppID %u",
  u8"%s  (ID: %llu)  speelt AppID %u",
  u8"%s  (ID: %llu)  pelaa AppID %u",
  u8"%s  (ID : %llu)  joue à l’AppID %u",
  u8"%s  (ID: %llu)  spielt AppID %u",
  u8"%s  (ID: %llu)  παίζει AppID %u",
  u8"%s  (ID: %llu)  játszik: AppID %u",
  u8"%s  (ID: %llu)  sta giocando ad AppID %u",
  u8"%s  (ID: %llu)  AppID %u をプレイ中",
  u8"%s  (ID: %llu)  AppID %u 플레이 중",
  u8"%s  (ID: %llu)  spiller AppID %u",
  u8"%s  (ID: %llu)  gra w AppID %u",
  u8"%s  (ID: %llu)  jogando AppID %u",
  u8"%s  (ID: %llu)  jogando AppID %u",
  u8"%s  (ID: %llu)  joacă AppID %u",
  u8"%s  (ID: %llu)  играет в AppID %u",
  u8"%s  (ID: %llu)  jugando AppID %u",
  u8"%s  (ID: %llu)  jugando AppID %u",
  u8"%s  (ID: %llu)  spelar AppID %u",
  u8"%s  (ID: %llu)  กำลังเล่น AppID %u",
  u8"%s  (ID: %llu)  AppID %u oynuyor",
  u8"%s  (ID: %llu)  грає в AppID %u",
  u8"%s  (ID: %llu)  đang chơi AppID %u",
  u8"%s  (ID: %llu)  igra AppID %u",
  u8"%s  (ID: %llu)  bermain AppID %u",
  u8"%s  (ID: %llu)  bermain AppID %u",
};


#endif // _STEAM_OVERLAY_TRANSLATIONS_H
