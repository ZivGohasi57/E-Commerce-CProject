import os

# --- הגדרות ---

# שם הקובץ הסופי שיווצר
OUTPUT_FILENAME = 'ALL_PROJECTS_EXPORT.txt'

# סיומות קבצים שאנחנו רוצים לשמור (קוד בלבד)
ALLOWED_EXTENSIONS = {
    # Web & Scripting
    '.py', '.js', '.jsx', '.ts', '.tsx', '.html', '.css', '.json',
    # C / C++ / C# / Java
    '.c', '.cpp', '.h', '.hpp', '.cs', '.java',
    # Database / Config / Docs
    '.sql', '.xml', '.md', '.txt'
}

# תיקיות שצריך להתעלם מהן (קבצים זמניים, ספריות כבדות וכו')
IGNORE_DIRS = {
    'node_modules', '.git', '.idea', '.vscode', '__pycache__',
    'bin', 'obj', 'venv', 'env', 'build', 'dist',
    'migrations', 'coverage', 'target', '.next', 'out'
}

# קבצים ספציפיים להתעלם מהם
IGNORE_FILES = {
    OUTPUT_FILENAME, 'collect_all.py', 'package-lock.json', 'yarn.lock', '.DS_Store'
}


def is_text_file(file_path):
    """בדיקה בסיסית שהקובץ הוא טקסט ולא תמונה/בינארי"""
    try:
        with open(file_path, 'r', encoding='utf-8') as f:
            f.read(1024)
        return True
    except:
        return False


def collect_projects_code():
    root_dir = os.getcwd()  # התיקייה הנוכחית

    print(f"Starting scan in: {root_dir}")

    with open(OUTPUT_FILENAME, 'w', encoding='utf-8') as outfile:
        outfile.write(f"=== ZIV GOHASI PORTFOLIO CODE DUMP ===\n")
        outfile.write(f"Generated from root folder containing all projects.\n\n")

        # רץ על כל התיקיות והקבצים באופן רקורסיבי
        for current_root, dirs, files in os.walk(root_dir):

            # סינון תיקיות שאנחנו לא רוצים להיכנס אליהן
            # (משנה את הרשימה dirs במקום כדי למנוע כניסה לעומק)
            dirs[:] = [d for d in dirs if d not in IGNORE_DIRS]

            for file in files:
                if file in IGNORE_FILES:
                    continue

                # בדיקת סיומת
                _, ext = os.path.splitext(file)
                if ext.lower() not in ALLOWED_EXTENSIONS:
                    continue

                full_path = os.path.join(current_root, file)

                # חישוב הנתיב היחסי (כדי שנראה למשל: PathWise/src/App.js)
                relative_path = os.path.relpath(full_path, root_dir)

                # זיהוי שם הפרויקט (התיקייה הראשונה בנתיב)
                project_name = relative_path.split(os.sep)[0]

                # דילוג על הסקריפט עצמו או קובץ הפלט אם הם בטעות נתפסו
                if project_name == OUTPUT_FILENAME or file == 'collect_all.py':
                    continue

                try:
                    if not is_text_file(full_path):
                        continue

                    with open(full_path, 'r', encoding='utf-8', errors='ignore') as infile:
                        content = infile.read()

                        # כתיבת כותרת לקובץ עם הפרדה ברורה
                        outfile.write(f"\n{'#' * 60}\n")
                        outfile.write(f"PROJECT: {project_name}\n")
                        outfile.write(f"FILE:    {relative_path}\n")
                        outfile.write(f"{'#' * 60}\n\n")

                        outfile.write(content)
                        outfile.write("\n\n")

                        print(f"[+] Added: {relative_path}")

                except Exception as e:
                    print(f"[-] Error reading {relative_path}: {e}")

    print(f"\nDone! All code saved to: {OUTPUT_FILENAME}")


if __name__ == "__main__":
    collect_projects_code()