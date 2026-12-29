Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4

  local function local5(arg1, arg2, arg3) -- lines 1003-1049
    local1.BACK_X = arg2
    local1.BACK_Z = arg3
    local1.UNIT = arg1
    local1.COUNT = 0
    SetUnitMotion(local1.UNIT, 0)
    local1.ax, local1.ay, local1.az = GetUnitPos(local1.UNIT)
    local1.cnt = 10
    while local1.cnt > 0 do
      local1.ax = local1.ax + local1.BACK_X
      local1.az = local1.az + local1.BACK_Z
      SetUnitPos(local1.UNIT, local1.ax, local1.ay, local1.az)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
    SetUnitFixMotionFlag(local1.UNIT, false)
    MoveUnit(local1.UNIT, 0, 0, 0, true)
    WaitMoveUnit(local1.UNIT)
  end

  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0052g.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1065-1079
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  HideParty(1, true)
  HideParty(2, true)
  if SearchUnitID(4) ~= -1 then
    UnloadUnit(SearchUnitID(4))
  end
  if SearchUnitID(2) ~= -1 then
    UnloadUnit(SearchUnitID(2))
  end
  if SearchUnitID(3) ~= -1 then
    UnloadUnit(SearchUnitID(3))
  end
  if SearchUnitID(1) ~= -1 then
    UnloadUnit(SearchUnitID(1))
  end
  local1.UNITID = GetGuildKafra()
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.LICIRU = LoadUnit(4, 19)
  local1.KAFRA = LoadUnit(20, local1.UNITID)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  RegistTalkInfoL("カプラ職員", "Kafra Staff　", "Kafra Staff　", local1.KAFRA)
  SetUnitPos(0, -0.5266, 0.0078, 0.1888)
  SetUnitPos(local1.LICIRU, 0.2847, 0.0078, 0.6481)
  local2, local3, local4 = GetUnitPos(0)
  SetUnitPos(local1.KAFRA, local2 - 0.25, local3, local4 - 0.25)
  SetUnitDir(0, 3)
  SetUnitDir(local1.KAFRA, 1)
  SetUnitDir(local1.LICIRU, 3)
  local1.DEMOCAMERA_Z = 0.3
  local1.camera = GetCameraDist()
  ChangeCameraDist(110)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.KAFRA)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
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
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(30, local2, local3, local4 + -0.25)
  SetUnitDir(0, 0)
  WaitTime(0.5)
  StartAutoEmotion(0, 10, 1.5)
  WaitTime(2)
  SetMes(5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(0, 0.5)
  MoveUnit(0, 0.5, 0, 0.25, true)
  MoveCamera(40, 0.65, 0, 0.35, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(6)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 1, 1)
  PlaySe(54)
  WaitTime(0.5)
  SetMes(7)
  WaitTime(0.5)
  MoveUnit(0, 0.15, 0, 0.1, true)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  local2, local3, local4 = GetMidpoint(0, local1.LICIRU)
  MoveCamera(20, local2, local3, local4 + -0.25)
  StartAutoEmotion(local1.LICIRU, 10, 3)
  WaitTime(4)
  SetMes(9)
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  StartAutoEmotion(local1.LICIRU, 7, 1)
  PlaySe(41)
  WaitTime(1)
  SetMes(11)
  WaitTime(0.5)
  SetMes(12)
  WaitTime(0.5)
  SetMes(13)
  WaitTime(0.5)
  StartAutoEmotion(0, 5, 1)
  PlaySe(55)
  WaitTime(1.5)
  SetMes(14)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(992)
  UnloadUnit(local1.KAFRA)
  UnloadUnit(local1.LICIRU)
  HideParty(1, false)
  HideParty(2, false)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(9)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  ChangeMap(5, 0, 0)
  Fadein(true, true, 60)
  WaitFade()
end
