do
  local local1 = {}
  local local2, local3, local4
  Fadeout(false, true, 0, 60)
  WaitFade()
  DeleteAllEnemy()

  local function MoveCameraToUnit(unit, duration) -- lines 1007-1011
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1015-1027
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function PlacePartyNearHero() -- lines 1033-1095
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    end
    if local1.dir == 4 then
      local1.dir = 2
    end
    if local1.dir == 7 then
      local1.dir = 0
    end
    if local1.dir == 5 then
      local1.dir = 0
    end
    if local1.PT1 ~= -1 then
      local1.P1t = {
        0.2,
        -0.3,
        -0.2,
        -0.3,
        -0.2,
        0.3,
        0.2,
        0.3
      }
      SetUnitPos(1, local1.x + local1.P1t[local1.dir * 2 + 1], local1.y, local1.z + local1.P1t[local1.dir * 2 + 2])
      SetUnitDir(1, local1.dir)
    end
    if local1.PT2 ~= -1 then
      local1.P2t = {
        0.4,
        -0.15,
        -0.4,
        -0.15,
        -0.4,
        0.15,
        0.4,
        0.15
      }
      SetUnitPos(2, local1.x + local1.P2t[local1.dir * 2 + 1], local1.y, local1.z + local1.P2t[local1.dir * 2 + 2])
      SetUnitDir(2, local1.dir)
    end
  end

  OnGameFlag(4000)
  LoadMesData("s0093g.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1109-1123
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  DispExtraCharacter(false)
  HideParty(1, true)
  HideParty(2, true)
  local1.SHA = LoadUnit(21, 32, 34, 10)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("謎の女性", "Mysterious Woman　", "Mysterious Woman　", local1.SHA)
  RegistTalkInfoL("シャーマン ", "Shaman　", "Shaman　", local1.SHA)
  local1.x, local1.y, local1.z = -8.94, 0.0078, -0.57
  SetUnitPos(local1.SHA, local1.x, local1.y, local1.z)
  SetUnitDir(local1.SHA, 1)
  local2, local3, local4 = GetUnitPos(local1.SHA)
  SetUnitPos(0, local1.x + 0.9 + 0.9, local1.y, local1.z - 0.25 + 1.2 + 1.2)
  SetUnitDir(0, 3)
  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.SHA)
  SetCameraPos(local1.x + 0.9, local1.y, local1.z - 0.25 + 1.2)
  WaitTime(0.5)
  PlayBgm(1)
  Fadein(true, false, 60)
  WaitFade()
  SetEventMoveSpeedRate(0, 0.6)
  MoveUnit(0, local1.x + 0.9, local1.y, local1.z + 1.2)
  WaitMoveUnit(0)
  StartAutoEmotion(0, 0, 1, 96, true)
  WaitTime(1)
  WaitTime(0.5)
  MoveCameraToUnit(local1.SHA, 60)
  WaitMoveCamera()
  WaitTime(0.5)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(0, 30)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(58)
  WaitTime(0.5)
  MoveCamera(20, local1.x + 0.15, local1.y, local1.z - 0.25 + 0.2)
  WaitMoveCamera()
  MoveUnit(0, local1.x + 0.3, local1.y, local1.z + 0.4)
  WaitMoveUnit(0)
  WaitTime(0.5)
  SetMes(59)
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(1)
  WaitTime(0.5)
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
  SetMes(13)
  WaitTime(0.5)
  SetMes(14)
  WaitTime(0.5)
  SetMes(15)
  WaitTime(0.5)
  SetMes(16)
  WaitTime(0.5)
  SetMes(17)
  WaitTime(0.5)
  SetMes(18)
  WaitTime(0.5)
  SetMes(19)
  WaitTime(0.5)
  SetMes(20)
  WaitTime(0.5)
  SetMes(21)
  WaitTime(0.5)
  SetMes(22)
  WaitTime(0.5)
  SetMes(23)
  WaitTime(0.5)
  SetMes(24)
  WaitTime(0.5)
  SetMes(25)
  WaitTime(0.5)
  SetMes(26)
  WaitTime(0.5)
  SetMes(27)
  WaitTime(0.5)
  SetMes(28)
  WaitTime(0.5)
  SetMes(29)
  WaitTime(0.5)
  SetMes(30)
  WaitTime(0.5)
  SetMes(31)
  WaitTime(0.5)
  SetMes(32)
  WaitTime(0.5)
  SetMes(33)
  WaitTime(0.5)
  SetMes(34)
  WaitTime(0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.SHA)
  CreateEffect(local1.x + 0.07, local1.y + 0.2, local1.z + 0.1, 2, 236)
  PlaySe(115, 60)
  WaitTime(1)
  PlaySe(4, 127)
  AddItem(22, 37, 1)
  SetMes(60)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(35)
  WaitTime(0.5)
  SetMes(36)
  WaitTime(0.5)
  SetMes(37)
  WaitTime(0.5)
  SetMes(38)
  WaitTime(0.5)
  SetMes(39)
  WaitTime(0.5)
  SetMes(40)
  WaitTime(0.5)
  SetMes(41)
  WaitTime(0.5)
  SetMes(42)
  WaitTime(0.5)
  SetMes(43)
  WaitTime(0.5)
  SetMes(44)
  WaitTime(0.5)
  SetMes(45)
  WaitTime(0.5)
  SetMes(46)
  WaitTime(0.5)
  SetMes(47)
  WaitTime(0.5)
  MoveCamera(45, 0.6, 0, 0.7, true)
  WaitMoveCamera()
  MoveUnit(0, 0.2, 0, 0.3, true)
  SetUnitAlpha(local1.SHA, 0.5, 1)
  SetMes(48)
  WaitTime(0.5)
  SetUnitDir(0, 3)
  SetMes(49)
  WaitTime(0.5)
  local1.eff = CreateEffect(local1.x, local1.y, local1.z, 2, 170, true, 1.5)
  MoveCameraBetween(0, local1.SHA, 90)
  WaitTime(0.5)
  SetMes(51)
  WaitTime(0.5)
  WaitTime(0.5)
  SetUnitAlpha(local1.SHA, 0, 1)
  PlaySe(42)
  Fadeout(true, false, 1, 60)
  SetMesAsync(52)
  WaitFade()
  DeleteEffect(local1.eff)
  Fadein(true, false, 90)
  WaitFade()
  WaitMes()
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(53)
  WaitTime(0.5)
  SetMes(55)
  WaitTime(0.5)
  SetMes(54)
  WaitTime(0.5)
  WaitTime(0.5)
  MoveCameraToUnit(0, 90)
  WaitTime(0.5)
  SetMes(56)
  WaitTime(0.5)
  WaitTime(0.5)
  SetMes(57)
  WaitTime(0.5)
  SetBgmVolume(0, 120)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(663)
  ClearTalkInfo()
  UnloadUnit(local1.SHA)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  UnloadMesData()
  DispExtraCharacter(true)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  WaitTime(0.5)
  PlayBgm(4)
  Fadein(true, true, 60)
  WaitFade()
  OffGameFlag(4001)
  OffGameFlag(4000)
end
