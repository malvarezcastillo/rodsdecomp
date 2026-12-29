Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0041c.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1019-1033
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.UNITID = 13
  local1.bUNITID = 14
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  local1.X = local1.X - 0.2
  local1.bX, local1.bY, local1.bZ = GetUnitPos(SearchUnitID(20, local1.bUNITID))
  local1.bZ = local1.bZ + -0.25 + 0.25
  local1.bX = local1.bX - 0.2
  DispExtraCharacter(false)
  local1.MALONE = LoadUnit(20, local1.UNITID)
  local1.G_MAS = LoadUnit(20, local1.bUNITID)
  SetUnitPos(local1.MALONE, local1.X, local1.Y, local1.Z)
  SetUnitPos(local1.G_MAS, local1.bX, local1.bY, local1.bZ)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("マローネ ", "Malone　", "Malone　", local1.MALONE)
  RegistTalkInfoL("ギルドマスター ", "Guildmaster　", "Guildmaster　", local1.G_MAS)
  local2, local3, local4 = GetUnitPos(local1.MALONE)
  SetUnitPos(0, local2 - 0.3, local3, local4 + 0.3)
  SetUnitDir(0, 2)
  SetUnitDir(local1.MALONE, 0)
  SetUnitDir(local1.G_MAS, 0)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.MALONE)
  SetCameraPos(local2, local3, local4 - 0.4)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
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
  SetMes(7)
  WaitTime(0.5)
  PlaySe(193, 127)
  Fadeout(true, false, 1, 1)
  WaitFade()
  Fadein(true, false, 60)
  WaitFade()
  AddJobExp(0, 300)
  SetMes(13)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  AddGuildFame(50)
  AddClearQuestCnt()
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(800)
  SetQuestID(-1)
  SetQuestTown(-1)
  UnloadUnit(local1.MALONE)
  UnloadUnit(local1.G_MAS)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(9)
  ChangeCameraDist(local1.camera, 1)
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
