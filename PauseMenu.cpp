#include "PauseMenu.h"
#include "Parameters.h"

PauseMenu::PauseMenu(sf::RenderWindow& window) : Menu(window) {
	mainBox = createBox(960.f, 520.f);
	optionsBox = createBox(280.f, 480.f);
	contextBox = createBox(620.f, 480.f);

	title = createText("Menu", 24);
	options = createText("Party\n\nItems\n\nSave Slots\n\nSettings\n\nQuit", 20);
	context = createText("Party Stats", 24);

	pointer = createPointer();
	optionCount = 5;
}

void PauseMenu::update(const float& dt) {
	switch (pointerPosition) {
	case 0:
		context.setString("Party Stats");
		break;
	case 1:
		context.setString("Items");
		break;
	case 2:
		context.setString("Save Slots");
		break;
	case 3:
		context.setString("Settings");
		break;
	case 4:
		context.setString("Quit to Title Screen");
		break;
	}

}

void PauseMenu::render() {
	beginMenuRender();

	//Position menu boxes
	mainBox.setPosition(32.f, 28.f);
	optionsBox.setPosition(52.f, 48.f);
	contextBox.setPosition(352.f, 48.f);

	//Position text
	title.setPosition(72.f, 68.f);
	options.setPosition(82.f, 128.f);
	context.setPosition(373.f, 68.f);

	//Draw menu boxes
	window.draw(mainBox);
	window.draw(optionsBox);
	window.draw(contextBox);

	//Draw text
	window.draw(title);
	window.draw(options);
	window.draw(context);

	//Update & draw pointer
	updatePointerPosition(
		pointer,
		67.f,
		133.f,
		Parameters::font.getLineSpacing(20) * 2.f
	);

	window.draw(pointer);

	endMenuRender();
}