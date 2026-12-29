SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
ClearTalkInfo()
do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0035c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1013-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, 15))
  local1.Z = local1.Z + -0.25 + 0.3
  DispExtraCharacter(false)
  local1.DADD = LoadUnit(20, 15)
  SetUnitPos(local1.DADD, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("親方", "Boss　", "Boss　", local1.DADD, 130)
  local2, local3, local4 = GetUnitPos(local1.DADD)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.3)
  SetUnitDir(0, 2)
  RegistTalkInfoL("親方", "Boss　", "Boss　", local1.DADD, 130)
  local1.camera = GetCameraDist()
  ChangeCameraDist(115)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.DADD)
  SetCameraPos(local2, local3, local4 - 0.4)
  WaitTime(0.5)
  PlayBgm(13)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  local1.ITEM_TYPE = 17
  local1.INDEX = 17
  local1.NUM = 1
  if CheckItemAdd(local1.ITEM_TYPE, local1.INDEX, local1.NUM) == 0 then
    OffGameFlag(85)
    AddItem(local1.ITEM_TYPE, local1.INDEX, local1.NUM)
    PlaySe(4, 127)
    SetMes(9)
    WaitTime(0.5)
    SetMes(1)
    WaitTime(0.5)
    SetMes(2)
    WaitTime(0.5)
    WaitTime(0.5)
    StartEmotion(0, 2)
    WaitTime(1)
    EndEmotion(0)
    WaitTime(0.5)
    SetMes(3)
    WaitTime(0.5)
    SetMes(4)
    WaitTime(0.5)
    WaitTime(0.5)
    StartAutoEmotion(local1.DADD, 22, 2, 128)
    WaitTime(0.5)
    SetMes(5)
    WaitTime(1)
    SetMes(6)
    WaitTime(0.5)
    SetMes(7)
    WaitTime(0.5)
    SetMes(8)
    WaitTime(0.5)
    OnGameFlag(689)
  else
    OnGameFlag(85)
    SetMes(10)
    WaitTime(0.5)
  end
  AddGuildFame(50)
  AddClearQuestCnt()
  SetBgmVolume(0, 120)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(742)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.DADD)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  WaitTime(0.5)
  PlayBgm(2)
  if CheckGameFlag(332) == true then
    ChangeScript("/script/event/famequest_subclear00.lbn")
    return
  elseif CheckGameFlag(334) == true then
    ChangeScript("/script/event/famequest_subclear01.lbn")
    return
  end
  Fadein(true, true, 60)
  WaitFade()
end
