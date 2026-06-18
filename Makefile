PP = g++ -std=c++17
RES = windres

F1 = Main
F2 = WinData
F3 = Proj
F4 = Proj_Dev

RC = Resources\Resource

APP = GameTime


all: $(APP).exe

cnsl: $(APP)_cnsl.exe

win: $(APP)_win.exe


$(APP).exe: $(F1).o $(F2).o $(F3).o $(F4).o $(RC).res
	$(PP) $^ -lgdi32 -o $@

$(APP)_cnsl.exe: $(F1).o $(F2).o $(F3).o $(F4).o $(RC).res
	$(PP) $^ -lgdi32 -o $@
	
$(APP)_win.exe: $(F1).o $(F2).o $(F3).o $(F4).o $(RC).res
	$(PP) $^ -lgdi32 -o $@ -Wl,--subsystem,windows


$(F1).o: $(F1).cpp
	$(PP) -c $<

$(F2).o: $(F2).cpp
	$(PP) -c $<

$(F3).o: $(F3).cpp
	$(PP) -c $<

$(F4).o: $(F4).cpp
	$(PP) -c $<

$(RC).res: $(RC).rc
	$(RES) $< -O coff -o $@


clean: 
	del *.o
	del $(RC).res

wipe:
	del *.o
	del $(RC).res
	del $(APP)*.exe


vi:
	vim *.cpp *.h -p
