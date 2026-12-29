do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0026b.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1013-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local1.CLIANT_UNITID = 10
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.CLIANT_UNITID))
  local1.Z = local1.Z + -0.25
  DispExtraCharacter(false)
  local1.GORDON = LoadUnit(20, 89)
  SetUnitPos(local1.GORDON, local1.X, local1.Y, local1.Z)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ゴードン ", "Gordon　", "Gordon　", local1.GORDON, 110)
  local2, local3, local4 = GetUnitPos(local1.GORDON)
  SetUnitPos(0, local2 + 0.3, local3, local4 + 0.2)
  SetUnitDir(0, 3)
  SetUnitDir(local1.GORDON, 1)
  DPRINT("before setting camera")
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.GORDON)
  SetCameraPos(local2, local3, local4 - 0.2)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  SetMes(0)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(UNITHERO)
  CreateEffect(local1.x - 0.07, local1.y + 0.25, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(1.4)
  StartAutoEmotion(local1.GORDON, 23, 2, 106)
  PlaySe(53)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  StartAutoEmotion(0, 30, 1)
  PlaySe(41)
  WaitTime(0.5)
  SetMes(2)
  WaitTime(0.5)
  SetMes(3)
  WaitTime(0.5)
  if CheckGameFlag(566) == true then
    SubItem(1, 9, 1)
  elseif CheckGameFlag(567) == true then
    SubItem(1, 13, 1)
  elseif CheckGameFlag(568) == true then
    SubItem(1, 19, 1)
  end
  OffGameFlag(566)
  OffGameFlag(567)
  OffGameFlag(568)
  OffGameFlag(564)
  AddMoney(2500)
  PlaySe(32, 127)
  SetMes(6)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(4)
  WaitTime(0.5)
  StartEmotion(local1.GORDON, 22, 106)
  SetMes(5)
  WaitTime(0.5)
  AddGuildFame(5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  EndEmotion(local1.GORDON)
  UnloadUnit(local1.GORDON)
  ClearTalkInfo()
  DispExtraCharacter(true)
  StopBgm(120)
  WaitFrame(60)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  OnGameFlag(565)
  OffGameFlag(563)
  OffGameFlag(564)
  UpdateOrderAble(4)
  ChangeMapDefaultPos(86, 0, 0)
  ChangeScript("/script/quest/bar_06.lbn")
  return
end
