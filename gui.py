import os
import subprocess
import tkinter as tk

# Folder of this script (the C programs are built here)
HERE = os.path.dirname(os.path.abspath(__file__))

# Dark theme colors
BG, BOX, FG = "#1e1e2e", "#2b2b3d", "#e0e0e0"
GREEN, RED, BLUE = "#50fa7b", "#ff5555", "#8be9fd"


def show(text, tag):
    # print text in the output box using a color tag
    box.insert(tk.END, text, tag)


def filled(*values):
    # check that no input box is empty
    if all(v.strip() for v in values):
        return True
    box.delete("1.0", tk.END)
    show("Error: please fill all the fields\n", "err")
    status.set("Invalid input")
    return False


def run(args):
    # run a C program, then show its output (green) and its errors (red)
    box.delete("1.0", tk.END)
    try:
        r = subprocess.run(args, cwd=HERE, capture_output=True, text=True)
    except FileNotFoundError:
        show("Program not found. Build it first (see README).\n", "err")
        status.set("Program not found")
        return
    show(r.stdout, "ok")
    show(r.stderr, "err")
    status.set("Done" if r.returncode == 0 else "Failed (exit code %d)" % r.returncode)


def do_write():
    if filled(file.get(), page_id.get(), text.get()):
        run(["./pageio", "write", file.get(), page_id.get(), text.get()])


def do_read():
    if filled(file.get(), page_id.get()):
        run(["./pageio", "read", file.get(), page_id.get()])


def do_verify():
    if filled(file.get(), page_id.get()):
        run(["./pageio", "verify", file.get(), page_id.get()])


def do_ws():
    if filled(window.get(), refs.get()):
        run(["./policy", "ws", window.get()] + refs.get().split())


def do_pff():
    if filled(refs.get()):
        run(["./policy", "pff"] + refs.get().split())


def add_row(parent, label, default, row):
    # one label + one entry box, returns the box value
    var = tk.StringVar(value=default)
    tk.Label(parent, text=label, bg=BG, fg=FG).grid(row=row, column=0, sticky="w", pady=2)
    tk.Entry(parent, textvariable=var, width=40, bg=BOX, fg=FG,
             insertbackground=FG).grid(row=row, column=1, padx=5)
    return var


def add_buttons(parent, items, row):
    # a row of buttons: items = [(name, function), ...]
    bar = tk.Frame(parent, bg=BG)
    bar.grid(row=row, column=0, columnspan=2, pady=6)
    for name, command in items:
        tk.Button(bar, text=name, command=command, bg=BOX, fg=FG,
                  width=12).pack(side="left", padx=4)


root = tk.Tk()
root.title("Fixed-Size Page I/O Tool")
root.configure(bg=BG)

tk.Label(root, text="Fixed-Size Page I/O Tool", font=("Arial", 16, "bold"),
         bg=BG, fg=BLUE).pack(pady=8)

# Part 1: page operations
f1 = tk.LabelFrame(root, text=" Page operations ", bg=BG, fg=FG, padx=10, pady=8)
f1.pack(fill="x", padx=12, pady=5)
file = add_row(f1, "File:", "data.bin", 0)
page_id = add_row(f1, "Page ID:", "0", 1)
text = add_row(f1, "Text:", "hello", 2)
add_buttons(f1, [("Write", do_write), ("Read", do_read), ("Verify", do_verify)], 3)

# Part 2: page replacement policies
f2 = tk.LabelFrame(root, text=" Replacement policies ", bg=BG, fg=FG, padx=10, pady=8)
f2.pack(fill="x", padx=12, pady=5)
refs = add_row(f2, "Pages:", "1 2 3 1 2 4 1 2 5 1 2 3", 0)
window = add_row(f2, "WS window:", "3", 1)
add_buttons(f2, [("Working Set", do_ws), ("PFF", do_pff)], 2)

# Output area
box = tk.Text(root, height=14, width=70, bg="#11111b", fg=FG, insertbackground=FG)
box.tag_config("ok", foreground=GREEN)
box.tag_config("err", foreground=RED)
box.pack(padx=12, pady=5)

status = tk.StringVar(value="Ready")
tk.Label(root, textvariable=status, bg=BG, fg=FG).pack(pady=4)

root.mainloop()

