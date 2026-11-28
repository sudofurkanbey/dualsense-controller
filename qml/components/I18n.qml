import QtQuick

QtObject {
    id: root
    property string lang: "en"

    readonly property var strings: ({
        en: {
            appTitle: "DualSense Controller",
            brandName: "DualSense",
            brandSub: "Native C11 / Qt 6 Engine",
            resetStock: "Reset to Stock",
            waitingController: "Waiting for Controller...",
            usbConn: "USB 2.0 (1000Hz • 1.0ms)",
            btConn: "Bluetooth (250Hz • 4.0ms)",

            tabCockpit: "Live Cockpit",
            tabTriggers: "Adaptive Triggers",
            tabHaptics: "Audio & Haptics",
            tabLighting: "Lighting & LED",
            tabProfiles: "Game Profiles",

            emuTitle: "Controller Emulation",
            emuX360Desc: "Active: Microsoft Xbox 360 (XInput) on /dev/uinput • 1000Hz",
            emuDS4Desc: "Active: Sony DualShock 4 on /dev/uinput • 1000Hz",
            emuNativeDesc: "Direct Native DualSense hardware pass-through",
            emuBtnNative: "Native DS",
            emuBtnX360: "Xbox 360",
            emuBtnDS4: "DualShock 4",
            testBrowser: "Test in Browser",

            triggerAppliedTitle: "Adaptive Trigger Applied",
            triggerAppliedMsg: "%1 effect enabled on %2.",

            // TriggerStudio
            tsTitle: "Adaptive Trigger Modes",
            tsSubtitle: "Configure physical trigger haptic effects. Select a mode, tune parameters, and press Apply to test.",
            tsSideLeft: "L2 (Left)",
            tsSideBoth: "Both",
            tsSideRight: "R2 (Right)",

            tsMode0Title: "Normal (Off)",
            tsMode0Desc: "Zero resistance, stock controller trigger feel.",
            tsMode1Title: "Spring Resistance (Feedback)",
            tsMode1Desc: "Smooth spring resistance that stiffens progressively as you pull.",
            tsMode2Title: "Semi-Auto Pistol (Weapon)",
            tsMode2Desc: "Crisp mechanical break wall. Resists to a point, then snaps clean.",
            tsMode3Title: "Automatic Machine Gun (Auto)",
            tsMode3Desc: "Rapid rhythmic recoil kickback via high-speed trigger oscillation.",
            tsMode4Title: "Bow & Arrow (Bow)",
            tsMode4Desc: "Drawstring tension curve that builds resistance until release.",
            tsMode5Title: "Rhythmic Galloping",
            tsMode5Desc: "Alternating dual-step rhythmic pulses across the trigger pull.",

            tsFineTune: "Fine-Tune Parameters",
            tsStrengthLabel: "Stiffness / Force Intensity",
            tsOverload: " (High Load)",
            tsProtected: " (Protected)",
            tsSafe: " (Safe)",
            tsLockActiveTitle: "Motor Safe-Zone Lock Active (Max 6)",
            tsLockActiveDesc: "Protects internal motor & plastic gears from premature wear.",
            tsHighTorqueTitle: "High Torque Warning (Level 7-8)",
            tsHighTorqueDesc: "High gear stress. Avoid sustained use at maximum stiffness.",
            tsLockOpenTitle: "Safe-Zone Lock Disabled (Range 1-8)",
            tsLockOpenDesc: "Full trigger motor torque unlocked up to level 8.",
            tsUnlockBtn: "Unlock",
            tsLockBtn: "Lock",
            tsToastUnlockTitle: "Motor Safe-Zone Unlocked",
            tsToastUnlockMsg: "Trigger force unlocked up to level 8. Use high torque mindfully.",
            tsToastLockTitle: "Safe-Zone Lock Enabled",
            tsToastLockMsg: "Trigger intensity capped at safe level 6 to protect internal gears.",

            tsStartDepth: "Effect Start Depth (Zone)",
            tsEndDepth: "Release / Snap Depth (End Zone)",
            tsFreqLabel: "Recoil Frequency / Speed (Hz)",
            tsDisableBtn: "Disable (Off)",
            tsApplyBtn: "Apply & Feel on Controller",

            // Audio & Haptics
            ahTitle: "Audio-to-Haptics (Voice-Coils)",
            ahSubtitle: "Direct uncompressed 48kHz acoustic transducers in DualSense handles",
            ahBadgeUsb: "USB ACTIVE",
            ahBadgeReq: "USB REQUIRED",
            ahStatusUsbTitle: "PipeWire 4-Channel Transducer Sink Ready",
            ahStatusUsbDesc: "Channels 3 & 4 (Rear) drive the haptic actuators without hijacking headphone audio.",
            ahStatusBtTitle: "Audio-to-Haptics Unavailable over Bluetooth",
            ahStatusBtDesc: "Sony hardware limits voice-coil PCM audio to USB connections. Over Bluetooth, DualSense Controller uses 1000Hz Dual HID Rumble Emulation.",
            ahLoopbackTitle: "Desktop Audio Loopback",
            ahLoopbackDesc: "Stream game bass & impact frequencies to haptic voice coils",
            ahGainLabel: "Voice-Coil Intensity (Gain)",
            ahTestBtn: "Feel 75Hz Voice-Coil Kick (Test)",

            rumbleTitle: "Dual-Motor HID Rumble",
            rumbleSubtitle: "Works identically on both USB and Bluetooth connections",
            rumbleBadgeBt: "BT ACTIVE",
            rumbleBadgeBoth: "USB + BT READY",
            rumbleNote: "HID Rumble uses standard DualSense motor telemetry packets (Report ID 0x02 on USB, 0x31 on BT) with zero audio latency.",
            rumbleHeavy: "Heavy Motor (Low Frequency Thud)",
            rumbleLight: "Light Motor (High Frequency Buzz)",
            rumblePulseBtn: "Pulse Motors (1.0s Auto-Stop Test)",

            // Lighting Panel
            lightTitle: "RGB Lightbar",
            lightRed: "Red",
            lightGreen: "Green",
            lightBlue: "Blue",
            playerTitle: "Player Indicator & Haptics",
            playerNumber: "Player Number",
            micTitle: "Microphone Mute LED",
            micOff: "Off",
            micSolid: "Solid Amber",
            micPulse: "Pulse",
            rumbleCardTitle: "Dual Rumble Motors (Vibration)",

            // Game Profiles
            profTitle: "Game Haptic Profiles",
            profSubtitle: "Calibrated trigger force curves, haptic behaviors, and RGB lighting for specific titles.",
            profActive: "ACTIVE",
            profApply: "Apply Profile",
            profTlouTitle: "The Last of Us Part I & II (Aim & Bow)",
            profTlouDesc: "L2: Aim Resistance (Spring Force 4) | R2: Bow Tension & Snap Release (Bow 7/8)",
            profFpsTitle: "FPS Tactical (CoD / CS2 / Apex)",
            profFpsDesc: "L2: Tactical Aim Stop (Wall 6) | R2: Rapid Auto Gun Recoil (10Hz Vibration)",
            profRaceTitle: "Gran Turismo & Racing Simulation",
            profRaceDesc: "L2: Progressive ABS Brake Pulse | R2: Heavy Throttle Resistance",
            profSpideyTitle: "Action Adventure (Spider-Man / GoW)",
            profSpideyDesc: "L2: Web Tension Pull (Bow 5/7) | R2: Heavy Impact Break (Weapon 7)",
            profStockTitle: "Stock Gamepad (Factory Default)",
            profStockDesc: "L2 & R2: Default Triggers Off | Lightbar: Sony Classic Blue"
        },
        tr: {
            appTitle: "DualSense Controller",
            brandName: "DualSense",
            brandSub: "Yerel C11 / Qt 6 Motoru",
            resetStock: "Stock Hale Dön",
            waitingController: "Kontrolcü Bekleniyor...",
            usbConn: "USB 2.0 (1000Hz • 1.0ms)",
            btConn: "Bluetooth (250Hz • 4.0ms)",

            tabCockpit: "Canlı Kokpit",
            tabTriggers: "Adaptif Tetikler",
            tabHaptics: "Ses & Haptik",
            tabLighting: "Işıklandırma & LED",
            tabProfiles: "Oyun Profilleri",

            emuTitle: "Kontrolcü Emülasyonu",
            emuX360Desc: "Aktif: /dev/uinput üzerinde Microsoft Xbox 360 (XInput) • 1000Hz",
            emuDS4Desc: "Aktif: /dev/uinput üzerinde Sony DualShock 4 • 1000Hz",
            emuNativeDesc: "Doğrudan yerel DualSense donanım geçişi",
            emuBtnNative: "Doğal DS",
            emuBtnX360: "Xbox 360",
            emuBtnDS4: "DualShock 4",
            testBrowser: "Tarayıcıda Test Et",

            triggerAppliedTitle: "Adaptif Tetik Uygulandı",
            triggerAppliedMsg: "%2 üzerinde %1 efekti etkinleştirildi.",

            // TriggerStudio
            tsTitle: "Adaptif Tetik Modları",
            tsSubtitle: "Fiziksel tetik haptik efektlerini yapılandırın. Mod seçin, ayarları yapın ve test etmek için Uygula'ya basın.",
            tsSideLeft: "L2 (Sol)",
            tsSideBoth: "Her İkisi",
            tsSideRight: "R2 (Sağ)",

            tsMode0Title: "Normal (Kapalı)",
            tsMode0Desc: "Sıfır direnç, fabrika çıkışı standart tetik hissi.",
            tsMode1Title: "Yay Direnci (Feedback)",
            tsMode1Desc: "Pürüzsüz yay direnci. Çektikçe mekanik olarak sertleşir.",
            tsMode2Title: "Yarı Otomatik Tabanca (Weapon)",
            tsMode2Desc: "Mekanik horoz düşürme. Belirli noktada direnir ve tık diye boşa düşer.",
            tsMode3Title: "Otomatik Makineli Tüfek (Auto)",
            tsMode3Desc: "Seri tak-tak-tak vuruş geri tepmesi. Tetik motoru titreşir.",
            tsMode4Title: "Ok ve Yay (Bow)",
            tsMode4Desc: "Ok ve yay mekanizması. Gerildikçe artan direnç ve fırlatma hissi.",
            tsMode5Title: "Ritmik Dörtnal (Galloping)",
            tsMode5Desc: "Dörtnal adım ritmi ile ardışık hafif darbeler.",

            tsFineTune: "İnce Ayar Parametreleri",
            tsStrengthLabel: "Sertlik / Kuvvet Yoğunluğu",
            tsOverload: " (Aşırı Yük)",
            tsProtected: " (Korumalı)",
            tsSafe: " (Güvenli)",
            tsLockActiveTitle: "Sağlıklı Eşik Kilidi Aktif (Maks 6)",
            tsLockActiveDesc: "Motor ve dişlileri aşınmaya karşı korur. Güvenli aralık.",
            tsHighTorqueTitle: "Yüksek Tork Uyarısı (Seviye 7-8)",
            tsHighTorqueDesc: "Dişli mekanizması zorlanabilir, uzun süreli kullanım önerilmez.",
            tsLockOpenTitle: "Koruma Kilidi Kapalı (Serbest 1-8)",
            tsLockOpenDesc: "Maksimum 8 seviyesine kadar tetik gücü seçilebilir.",
            tsUnlockBtn: "Kilidi Aç",
            tsLockBtn: "Kilitle",
            tsToastUnlockTitle: "Motor Koruma Kilidi Açıldı",
            tsToastUnlockMsg: "Tetik direnci seviye 8'e kadar açıldı. Aşırı zorlamamaya dikkat edin.",
            tsToastLockTitle: "Sağlıklı Eşik Kilidi Devrede",
            tsToastLockMsg: "Tetik direnci dişlileri korumak için güvenli 6 seviyesine sınırlandı.",

            tsStartDepth: "Efekt Başlangıç Derinliği",
            tsEndDepth: "Bırakma / Kırılma Derinliği",
            tsFreqLabel: "Geri Tepme Frekansı / Hızı (Hz)",
            tsDisableBtn: "Kapat (Off)",
            tsApplyBtn: "Uygula & Kolda Hisset",

            // Audio & Haptics
            ahTitle: "Sesten Haptik Titreşim (Voice-Coils)",
            ahSubtitle: "DualSense tutamaçlarında sıkıştırılmamış 48kHz akustik dönüştürücüler",
            ahBadgeUsb: "USB AKTİF",
            ahBadgeReq: "USB GEREKLİ",
            ahStatusUsbTitle: "PipeWire 4 Kanallı Dönüştürücü Hazır",
            ahStatusUsbDesc: "3 ve 4. kanallar (Arka) kulaklık sesini bozmadan haptik aktüatörleri sürer.",
            ahStatusBtTitle: "Bluetooth Üzerinden Ses Haptiği Kullanılamaz",
            ahStatusBtDesc: "Sony donanımı PCM ses haptiğini yalnızca USB ile sınırlar. Bluetooth'ta DualSense Controller 1000Hz Çift HID Titreşim kullanır.",
            ahLoopbackTitle: "Masaüstü Ses Döngüsü (Loopback)",
            ahLoopbackDesc: "Oyun bas ve darbe frekanslarını haptik bobinlere aktar",
            ahGainLabel: "Ses Bobini Yoğunluğu (Kazanç)",
            ahTestBtn: "75Hz Ses Bobini Vuruşunu Test Et",

            rumbleTitle: "Çift Motor HID Titreşim",
            rumbleSubtitle: "Hem USB hem Bluetooth bağlantısında aynı şekilde çalışır",
            rumbleBadgeBt: "BT AKTİF",
            rumbleBadgeBoth: "USB + BT HAZIR",
            rumbleNote: "HID Titreşim, sıfır ses gecikmesiyle standart motor telemetri paketlerini (USB'de 0x02, BT'de 0x31) kullanır.",
            rumbleHeavy: "Ağır Motor (Düşük Frekans Darbe)",
            rumbleLight: "Hafif Motor (Yüksek Frekans Vızıltı)",
            rumblePulseBtn: "Motorları Test Et (1.0sn Otomatik Dur)",

            // Lighting Panel
            lightTitle: "RGB Işık Çubuğu",
            lightRed: "Kırmızı",
            lightGreen: "Yeşil",
            lightBlue: "Mavi",
            playerTitle: "Oyuncu Göstergesi & Titreşim",
            playerNumber: "Oyuncu Numarası",
            micTitle: "Mikrofon Susturma LED'i",
            micOff: "Kapalı",
            micSolid: "Sabit Kehribar",
            micPulse: "Nabız",
            rumbleCardTitle: "Çift Titreşim Motoru",

            // Game Profiles
            profTitle: "Oyun Haptik Profilleri",
            profSubtitle: "Seçili oyunlar için kalibre edilmiş tetik eğrileri, haptik tepkiler ve RGB ışıklandırma.",
            profActive: "AKTİF",
            profApply: "Profili Uygula",
            profTlouTitle: "The Last of Us Part I & II (Nişan & Yay)",
            profTlouDesc: "L2: Nişan Direnci (Yay 4) | R2: Yay Gerginliği & Bırakma (Bow 7/8)",
            profFpsTitle: "FPS Taktik (CoD / CS2 / Apex)",
            profFpsDesc: "L2: Taktik Nişan Duvarı (6) | R2: Seri Otomatik Silah Tepmesi (10Hz)",
            profRaceTitle: "Gran Turismo & Yarış Simülasyonu",
            profRaceDesc: "L2: Kademeli ABS Fren Titreşimi | R2: Ağır Gaz Pedalı Direnci",
            profSpideyTitle: "Aksiyon Macera (Spider-Man / GoW)",
            profSpideyDesc: "L2: Ağ Gerilimi (Yay 5/7) | R2: Ağır Darbe Kırılması (Silah 7)",
            profStockTitle: "Stock Kol (Fabrika Varsayılanı)",
            profStockDesc: "L2 & R2: Tetikler Kapalı | Işık Çubuğu: Klasik Sony Mavisi"
        }
    })

    function t(key) {
        var current = lang;
        var dict = strings[current] || strings["en"];
        if (dict[key] !== undefined) return dict[key];
        if (strings["en"][key] !== undefined) return strings["en"][key];
        return key;
    }
}
