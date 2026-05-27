import sys

from colorama import Fore, Back, Style


class Log:
    def exception(
        self, exception, message=None, error=None, error_description=None, errors=None
    ):
        print(Fore.RED + f"[EXCEPTION]: {message}: {exception}" + Style.RESET_ALL)
        if error:
            print(Fore.RED + f"{error}: {error_description}:{errors}" + Style.RESET_ALL)

    def error(self, message):
        print(Fore.RED + f"[ERROR]: {message}" + Style.RESET_ALL)

    def warning(self, message):
        print(Fore.YELLOW + f"[WARNING]: {message}" + Style.RESET_ALL)

    def info(self, message):
        print(f"[INFO]: {message}" + Style.RESET_ALL)

    def message(self, message):
        print(Fore.LIGHTCYAN_EX + f"[MESSAGE]: {message}" + Style.RESET_ALL)

    def success(self, message):
        print(Fore.GREEN + f"[SUCCESS]: {message}" + Style.RESET_ALL)

    def fatal(self, message):
        print(Fore.RED + f"[FATAL ERROR]: {message}" + Style.RESET_ALL)
        print(Fore.RED + "[Error State]: Exit from application." + Style.RESET_ALL)
        sys.exit(1)