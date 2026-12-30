#!/usr/bin/env python3
"""Play the WebAssembly game on the 'Play' page of a built website.

Usage: test_play_page.py <URL of the play page>

The game must show its menu, in which another singer is picked.
Then, three computers play a game, until the winner is shown.
After that, the menu must be shown again.
"""
import sys
import time

import cv2
import numpy
from playwright.sync_api import sync_playwright

TIMEOUT_SECS = 60
# How well an image is recognized, at most 1.0
MIN_MATCH = 0.98
SQUARE_SIZE = 50
# The part of an image at each side that is ignored
EDGE = 5
GAME_TIMEOUT_SECS = 120


def read_sprite(name):
    """Get the image, without its edges, as these can be transparent."""
    return cv2.imread(f"K3OpEenRij{name}.png")[EDGE:-EDGE, EDGE:-EDGE]


def main():
    url = sys.argv[1]
    errors = []
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch()
        page = browser.new_page(viewport={"width": 1280, "height": 900})
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.on("console", lambda m: print(f"console: {m.text}"))
        page.goto(url)
        frame = page.locator("iframe")

        def find(name):
            """Get the places in the game at which this image is."""
            data = numpy.frombuffer(frame.screenshot(), numpy.uint8)
            shot = cv2.imdecode(data, cv2.IMREAD_COLOR)
            # Compare absolute colors, as an empty square is nearly even
            diff = cv2.matchTemplate(shot, read_sprite(name),
                                     cv2.TM_SQDIFF_NORMED)
            # Best matches first, ignore the shifted copies of these
            rows, columns = numpy.where(diff < 1.0 - MIN_MATCH)
            places = []
            for i in numpy.argsort(diff[rows, columns], kind="stable"):
                x, y = int(columns[i]), int(rows[i])
                if all(max(abs(x - a), abs(y - b)) > SQUARE_SIZE // 2
                       for a, b in places):
                    places.append((x, y))
            return [(x - EDGE, y - EDGE) for x, y in places]

        def wait_for(name, number):
            print(f"Waiting for {number} x {name}")
            deadline = time.time() + TIMEOUT_SECS
            places = find(name)
            while time.time() < deadline and len(places) != number:
                time.sleep(0.2)
                places = find(name)
            assert len(places) == number, f"{name} at {places}"
            return places

        def click(x, y):
            frame.click(position={"x": x + SQUARE_SIZE // 2,
                                  "y": y + SQUARE_SIZE // 2})

        # The menu: the current members of K3 are played by humans
        computers = wait_for("ComputerGrey", 3)
        assert not errors, errors
        x, y = wait_for("Hanne", 1)[0]
        print("Picking the next red-haired singer")
        click(x, y)
        wait_for("Tyler", 1)
        print("Letting the computer play all singers")
        for place in computers:
            click(*place)
        for name in ("Computer1", "Computer2", "Computer3"):
            wait_for(name, 1)
        print("Clicking 'Begin spel', which is left of the singers")
        click(x - 105, y - 5)

        print("Waiting for the game to start and to end")
        singers = ("Tyler", "Marthe", "Julia")
        deadline = time.time() + TIMEOUT_SECS
        while time.time() < deadline and find("Computer1"):
            time.sleep(0.05)
        assert not find("Computer1"), "The game did not start"
        deadline = time.time() + GAME_TIMEOUT_SECS
        # During the game, the singers that do not have the turn are grey
        while time.time() < deadline and any(find(name + "Grey")
                                             for name in singers):
            time.sleep(0.2)
        time.sleep(1)
        winners = [place for name in singers for place in find(name)]
        # A draw, which is rare, has no singer
        assert len(winners) <= 1, winners
        print(f"The winner is at {winners}")
        size = frame.bounding_box()
        x = size["width"] // 2 - SQUARE_SIZE // 2
        y = winners[0][1] if winners else size["height"] // 2 - 25
        print("Clicking 'OK', which is below the winner")
        click(x, y + 60)
        wait_for("Computer1", 1)
        assert not errors, errors
        browser.close()
    print("OK: the game can be played")


if __name__ == "__main__":
    main()
