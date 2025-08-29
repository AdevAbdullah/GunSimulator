#include <print>
#include <iostream>
#include <string>
#include <algorithm>
#include <Windows.h>
#include <mmsystem.h>

#pragma comment(lib, "Winmm.lib")

void not_implemented(const std::string& message = "No message", size_t time = 2000) {
	system("cls");
	std::print("{}", message);
	Sleep(time);
	system("cls");
}

void set_console_color(size_t color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

struct Kar98k {
private:
	const size_t MAX_AMMO_LIMIT_IN_CHAMBER = 5;
	const std::string gun_name = "Karabiner 98 Kurz";
	const std::string type_of_rifle = "Bolt-Action Rifle";
	size_t ammo_in_chamber = 0;
	bool bolt_open = false;
	const std::string type_of_ammo = "7.92x57mm Mauser";
	bool gun_shooted = false;
	enum class SafetyPosition { SAFE_LOCKED, SAFE_BOLT_OPERABLE, FIRE };
	SafetyPosition safety = SafetyPosition::SAFE_LOCKED;
public:
	void print_gun_name() { 
		system("cls");  
		std::print("Gun Name       : {}\n", gun_name);
		std::print("Rifle Type     : {}\n", type_of_rifle);
		std::print("Ammo Type      : {}\n", type_of_ammo);
		std::string safety_state;
		switch (safety) {
			case SafetyPosition::SAFE_LOCKED:        safety_state = "Safe - Bolt Locked"; break;
			case SafetyPosition::SAFE_BOLT_OPERABLE: safety_state = "Safe - Bolt Operable"; break;
			case SafetyPosition::FIRE:               safety_state = "Fire"; break;
		}
		std::print("Safety Position: {}\n", safety_state);
		Sleep(7000); 
		system("cls");
	}
	void show_bullets() { system("cls"); std::print("Current ammo: {}/{} bullets in the chamber.\n", ammo_in_chamber, MAX_AMMO_LIMIT_IN_CHAMBER); Sleep(6000); system("cls"); }
	void open_bolt() {

		if (safety != SafetyPosition::SAFE_BOLT_OPERABLE && safety != SafetyPosition::FIRE) {
			system("cls");
			std::print("The bolt is locked! Set it to either bolt operable or fire.\n");
			Sleep(3000);
			system("cls");
			return;
		}

		if (!bolt_open) {
			bolt_open = true;
			system("cls");

			if (gun_shooted) {
				PlaySound(TEXT("audio\\bolt_back_with_eject.wav"), NULL, SND_FILENAME | SND_ASYNC);
				gun_shooted = false;
				std::print("You pull back the bolt. The spent cartridge is ejected.\n");
			} else {
				PlaySound(TEXT("audio\\bolt_back.wav"), NULL, SND_FILENAME | SND_ASYNC);
				std::print("You pulled back the bolt. The chamber is now open.\n");
			}

			Sleep(3000);
			system("cls");
		}
		else {
			system("cls");
			std::print("The bolt is already open.\n");
			Sleep(2000);
			system("cls");
		}
	}
	void close_bolt() {

		if (safety == SafetyPosition::SAFE_LOCKED) {
			system("cls");
			std::print("The bolt is locked! Set safety to either bolt operable or fire.");
			Sleep(3000);
			system("cls");
			return;
		}

		if (bolt_open) {
			bolt_open = false;
			system("cls");
			PlaySound(TEXT("audio\\bolt_forward.wav"), NULL, SND_FILENAME | SND_ASYNC);
			std::print("You push the bolt forward. The chamber is now closed.\n");
			Sleep(3000);
			system("cls");
		} else {
			system("cls");
			std::print("The bolt is already closed.\n");
			Sleep(2000);
			system("cls");
		}
	}
	void reload_gun() {

		if (!bolt_open) {
			system("cls");
			std::print("You must open the bolt before reloading bullets!");
			Sleep(3000);
			system("cls");
			return;
		}

		if (ammo_in_chamber == MAX_AMMO_LIMIT_IN_CHAMBER) {
			system("cls");
			std::print("Bullets are already loaded into chamber!");
			Sleep(3000);
			system("cls");
			return;
		}
		std::string option;
		system("cls");

		while(true) {
			std::print("Choose a way to reload the gun:\n");
			std::print("1. Reload ammo one by one (Slower - do this if your bullets are not exactly 0)\n");
			std::print("2. Reload ammo via a stripper clip (Faster - fills the chamber completely)\n");
			std::print("3. Exit\n");
			std::cin >> option;

			if (!std::all_of(option.begin(), option.end(), ::isdigit)) {
				system("cls");
				std::print("Only integers are allowed!");
				Sleep(3000);
				system("cls");
				continue;
			}

			if (std::stoi(option) == 3) {
				return;
			}

			if (std::stoi(option) > 3 || std::stoi(option) <= 0) {
				system("cls");
				std::print("Bounds exceeded!");
				Sleep(3000);
				system("cls");
				continue;
			}

			break;
		}

		system("cls");

		int convertedOption = std::stoi(option);

		if (convertedOption == 1) {
			if (ammo_in_chamber == MAX_AMMO_LIMIT_IN_CHAMBER) {
				system("cls");
				std::print("Chamber is already full! Cannot add more bullets.\n");
				Sleep(3000);
				system("cls");
				return;
			}

			for (; ammo_in_chamber < MAX_AMMO_LIMIT_IN_CHAMBER; ammo_in_chamber++) {
				std::print("\r{}/{} bullets loaded", ammo_in_chamber + 1, MAX_AMMO_LIMIT_IN_CHAMBER);
				PlaySound(TEXT("audio\\computer-mouse-click-351398.wav"), NULL, SND_FILENAME | SND_ASYNC);
				std::fflush(stdout);
				Sleep(2000);
			}
		}
		else {

			ammo_in_chamber = MAX_AMMO_LIMIT_IN_CHAMBER;
			PlaySound(TEXT("audio/computer-mouse-click-351398.wav"), NULL, SND_FILENAME | SND_ASYNC);
			std::print("Stripper clip used. Chamber is now full: {}/{} bullets\n", ammo_in_chamber, MAX_AMMO_LIMIT_IN_CHAMBER);
			Sleep(3000);
		}

		system("cls");
	}
	void shoot_gun() {

		if (!(safety == SafetyPosition::FIRE)) {
			system("cls");
			std::print("You can't shoot! The safety should be set to fire.\n");
			Sleep(4000);
			system("cls");
			return;
		}

		if (bolt_open) {
			system("cls");
			std::print("You can't shoot! The bolt is open.\n");
			Sleep(2000);
			system("cls");
			return;
		}

		if (ammo_in_chamber <= 0) {
			system("cls");
			PlaySound(TEXT("audio/empty_gun_sound.wav"), NULL, SND_FILENAME | SND_ASYNC);
			std::print("No bullets left! Try opening the bolt and reloading.\n");
			Sleep(2000);
			system("cls");
			return;
		}

		if (gun_shooted) {
			system("cls");
			std::print("Warning: There is still a spent cartridge in the chamber!\n");
			std::print("Cycle the bolt to eject it.\n");
			Sleep(3000);
			system("cls");
			return;
		}

		ammo_in_chamber--;
		gun_shooted = true;
		system("cls");
		std::print("{}/{} bullets remaining.\n", ammo_in_chamber, MAX_AMMO_LIMIT_IN_CHAMBER);
		PlaySound(TEXT("audio\\shoot_sound.wav"), NULL, SND_FILENAME | SND_ASYNC);
		Sleep(2000);
		system("cls");
	}
	void set_safety_lock() {
		system("cls");
		std::print("Set Safety Position:\n");
		std::print("1. Safe - Bolt Locked\n");
		std::print("2. Safe - Bolt Operable\n");
		std::print("3. Fire\n");
		std::print("4. Help\n");
		std::string choice;
		std::cin >> choice;

		if (!std::all_of(choice.begin(), choice.end(), ::isdigit)) {
			not_implemented("Invalid input!", 2000);
			return;
		}

		int option = std::stoi(choice);

		if(option == 4) {
			system("cls");
			std::print("=== Safety Help ===\n\n");
			std::print("1. Safe - Bolt Locked: The rifle cannot fire and the bolt is locked.\n");
			std::print("2. Safe - Bolt Operable: You can open and close the bolt, but cannot fire.\n");
			std::print("3. Fire: Rifle can be fired, but handle carefully!\n\n");
			std::print("Press any key to return...\n");
			std::cin.ignore();
			std::cin.get();
			return;
		}

		SafetyPosition oldSafety = safety;

		switch (option) {
			case 1: safety = SafetyPosition::SAFE_LOCKED; break;
			case 2: safety = SafetyPosition::SAFE_BOLT_OPERABLE; break;
			case 3: safety = SafetyPosition::FIRE; break;
			default: not_implemented("Invalid option!", 2000); return;
		}

		int clicks = 0;

		if (oldSafety == SafetyPosition::SAFE_LOCKED && safety == SafetyPosition::SAFE_BOLT_OPERABLE) clicks = 1;
		else if (oldSafety == SafetyPosition::SAFE_LOCKED && safety == SafetyPosition::FIRE) clicks = 2;
		else if (oldSafety == SafetyPosition::SAFE_BOLT_OPERABLE && safety == SafetyPosition::FIRE) clicks = 1;
		else if (oldSafety == SafetyPosition::SAFE_BOLT_OPERABLE && safety == SafetyPosition::SAFE_LOCKED) clicks = 1;
		else if (oldSafety == SafetyPosition::FIRE && safety == SafetyPosition::SAFE_BOLT_OPERABLE) clicks = 1;
		else if (oldSafety == SafetyPosition::FIRE && safety == SafetyPosition::SAFE_LOCKED) clicks = 2;

		for (int i = 0; i < clicks; i++) {
			PlaySound(TEXT("audio/computer-mouse-click-351398.wav"), NULL, SND_FILENAME | SND_ASYNC);
			Sleep(1000);
		}

		std::print("Safety set successfully.\n");
		Sleep(1500);
		system("cls");
	}
};

int main() {
    Kar98k kar98k;
    bool running = true;
    std::string choice;

    while (running) {
        system("cls");

        set_console_color(15);
        std::print("=== Kar98k Simulator ===\n");

        std::print("1. Show gun info\n");
        set_console_color(14);
        std::print("2. Set safety lock\n");
        set_console_color(15);
        std::print("3. Open bolt\n");
        std::print("4. Close bolt\n");
        std::print("5. Reload gun\n");
        set_console_color(11);
        std::print("6. Show bullets in chamber\n");
        set_console_color(12);
        std::print("7. Shoot gun\n");
        set_console_color(15);
        std::print("8. Exit\n");

        set_console_color(15);
        std::print("Choose an option: ");
        std::cin >> choice;

        if (!std::all_of(choice.begin(), choice.end(), ::isdigit)) {
			system("cls");
            set_console_color(12);
            std::print("Invalid input! Only numbers allowed.\n");
            Sleep(2000);
			system("cls");
            continue;
        }

        int option = std::stoi(choice);

        switch (option) {
            case 1: kar98k.print_gun_name(); break;
            case 2: kar98k.set_safety_lock(); break;
            case 3: kar98k.open_bolt(); break;
            case 4: kar98k.close_bolt(); break;
            case 5: kar98k.reload_gun(); break;
            case 6: kar98k.show_bullets(); break;
            case 7: kar98k.shoot_gun(); break;
            case 8: running = false; break;
            default:
				system("cls");
                set_console_color(12);
                std::print("Invalid option! Try again.\n");
                Sleep(2000);
				system("cls");
        }
    }

    set_console_color(15);
    std::print("Exiting simulator. Goodbye!\n");
    Sleep(1500);
}