Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function GetMidpoint(unit1, unit2) -- lines 1003-1017
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local local3, local4, local5
  StopBgm(60)
  PlayBgm(13)
  LoadMesData("s0098c.msg")
  DispExtraCharacter(false)
  local1.UNITID = 7
  SetUnitPos(0, 0, 0.0078, 0.15)
  local1.BOY = LoadUnit(20, local1.UNITID)
  local3, local4, local5 = GetUnitPos(0)
  SetUnitPos(local1.BOY, local3 + 0.25, local4, local5 - 0.25)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("青年", "Young Man　", "Young Man　", local1.BOY)
  SetUnitDir(0, 2)
  SetUnitDir(local1.BOY, 3)
  local1.camera = GetCameraDist()
  ChangeCameraDist(120, 1)
  EventCameraMode()
  local3, local4, local5 = GetMidpoint(0, local1.BOY)
  SetCameraPos(local3, local4, local5 + -0.25)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(1)
  StartAutoEmotion(local1.BOY, 2, 1)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
  local1.ITEM_TYPE = 5
  local1.INDEX = 63
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    OffGameFlag(85)
    AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
    PlaySe(4, 127)
    SetMes(2)
    WaitTime(0.5)
    SetMes(3)
    WaitTime(0.5)
    OnGameFlag(694)
  else
    OnGameFlag(85)
    SetMes(4)
    WaitTime(0.5)
  end
  AddGuildFame(100)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  SetQuestID(-1)
  SetQuestTown(-1)
  ClearTalkInfo()
  if CheckGameFlag(694) == true then
    UnloadUnit(SearchUnitID(20, local1.UNITID))
  end
  UnloadUnit(local1.BOY)
  DispExtraCharacter(true)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  OnGameFlag(1342)
  UnloadMesData()
  PlayBgm(9)
  Fadein(true, true, 60)
  WaitFade()
end
