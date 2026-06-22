from tkinter import *
from PIL import Image, ImageTk

win = Tk()
win.title("Time Calc")
win.geometry("720x480") # à voir plus tard
win.config(background="#b6b6b6")
win.overrideredirect(True)

title_bar = Frame(win, bg="#000080", height=25)
title_bar.pack(fill=X)

title_content = Frame(title_bar, bg="#000080")
title_content.pack(side=LEFT, padx=(5, 0))

width, height = 25, 25
canvas = Canvas(title_content, height=height, width=width, bg="#000080", 
                bd=0, highlightthickness=0)

title_label = Label(title_content, text="Application", fg="#ffffff", bg="#000080", font=("Courier", 10, "bold"))
title_label.pack(side=LEFT, padx=(5, 0))

def close_window():
    global exit_text
        
    for widget in frame.winfo_children():
        widget.destroy()

    win.destroy()

close_button = Button(title_bar, text="X", font=("Courier", 10, "bold"), activebackground="#ff0000", 
                      bg="#000080", fg="#ffffff", bd=2, relief=RAISED, command=close_window)
close_button.pack(side=RIGHT)

full_screen_button = Button(title_bar, text="□", font=("Courier", 10, "bold"), activebackground="#ffffff",
                            bg="#000080", fg="#ffffff", bd=2, relief=RAISED)
full_screen_button.pack(side=RIGHT)

compress_win_button = Button(title_bar, text="_", font=("Courier", 10, "bold"), activebackground="#ffffff",
                             bg="#000080", fg="#ffffff", bd=2, relief=RAISED)
compress_win_button.pack(side=RIGHT)

frame = Frame(win, bg="#b6b6b6", relief=SUNKEN, bd=2)
frame.pack(pady=20, expand=True, fill=BOTH, padx=20)

win.mainloop()