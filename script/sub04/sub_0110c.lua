SetBgmVolume(0, 120)
Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  LoadMesData("s0110c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1013-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.UNITID = 85
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  DispExtraCharacter(false)
  local1.LEICHEL = LoadUnit(20, local1.UNITID)
  SetUnitPos(local1.LEICHEL, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("レイチェル ", "Rachel　", "Rachel　", local1.LEICHEL)
  local2, local3, local4 = GetUnitPos(local1.LEICHEL)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.3)
  SetUnitDir(0, 2)
  SetUnitDir(local1.LEICHEL, 0)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.LEICHEL)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  PlayBgm(13)
  SetMes(0)
  WaitTime(0.5)
  StartAutoEmotion(local1.LEICHEL, 0, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(local1.LEICHEL, 22)
  SetMes(3)
  WaitTime(0.5)
  EndEmotion(local1.LEICHEL)
  AddItem(22, 49, 1)
  PlaySe(4, 127)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  AddGuildFame(50)
  AddClearQuestCnt()
  SetBgmVolume(0, 120)
  Fadeout(true, true, 0, 60)
  WaitFade()
  WaitTime(1)
  OnGameFlag(439)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.LEICHEL)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  PlayBgm(2)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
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
