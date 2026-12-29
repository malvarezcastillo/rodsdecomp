Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0025c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1023-1037
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.UNITID = 39
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  local1.X = local1.X - 0.2
  DispExtraCharacter(false)
  local1.JIM = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.JIM, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ジム ", "Jim　", "Jim　", local1.JIM)
  local2, local3, local4 = GetUnitPos(local1.JIM)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.3)
  SetUnitDir(0, 2)
  SetUnitDir(local1.JIM, 0)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.JIM)
  SetCameraPos(local2, local3, local4 - 0.4)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(0, 16, 1)
  PlaySe(55)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  local1.ITEM_TYPE = 21
  local1.INDEX = 43
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    OffGameFlag(85)
    AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
    PlaySe(4, 127)
    SetMes(11)
    WaitTime(0.5)
    StartAutoEmotion(0, 2, 1)
    WaitTime(1)
    SetMes(7)
    WaitTime(0.5)
    SetMes(8)
    WaitTime(0.5)
    SetMes(9)
    WaitTime(0.5)
    SetMes(10)
    WaitTime(0.5)
    OnGameFlag(688)
  else
    OnGameFlag(85)
    SetMes(12)
    WaitTime(0.5)
  end
  AddClearQuestCnt()
  AddGuildFame(50)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(460)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.JIM)
  if CheckGameFlag(688) == true then
    UnloadUnit(SearchUnitID(20, local1.UNITID))
  end
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(3)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  Fadein(true, true, 60)
  WaitFade()
end
