Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1005-1067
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

  local function MoveCameraToUnit(unit, duration) -- lines 1075-1079
    local1.a1, local1.b1, local1.c1 = GetUnitPos(unit)
    MoveCamera(duration, local1.a1, local1.b1, local1.c1 + -0.25)
  end

  local function MoveCameraBetween(unit1, unit2, duration) -- lines 1083-1095
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    MoveCamera(duration, local1.ra, local1.rb, local1.rc + -0.25)
  end

  local function SetCameraToUnit(unit) -- lines 1099-1105
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local function TurnToUnit(unit, target) -- lines 1109-1139
    local1.x1, local1.y1, local1.z1 = GetUnitPos(unit)
    local1.x2, local1.y2, local1.z2 = GetUnitPos(target)
    if local1.z1 <= local1.z2 then
      if local1.x1 <= local1.x2 then
        SetUnitDir(unit, 1)
      else
        SetUnitDir(unit, 0)
      end
    elseif local1.x1 <= local1.x2 then
      SetUnitDir(unit, 2)
    else
      SetUnitDir(unit, 3)
    end
  end

  local function JumpUnit(unit, height) -- lines 1143-1165
    local1.t = {
      0.1,
      0.09,
      0.08,
      0.07,
      0.06,
      0.05,
      0.04,
      0.03,
      0.02,
      0.01,
      0,
      -0.01,
      -0.02,
      -0.03,
      -0.04,
      -0.05,
      -0.06,
      -0.07,
      -0.08,
      -0.09,
      -0.1
    }
    local1.cnt = 1
    local1.py = 0
    local1.jx, local1.jy, local1.jz = GetUnitOffset(unit)
    while local1.cnt < 22 do
      local1.py = local1.py + local1.t[local1.cnt] * 0.5 * height
      SetUnitOffset(unit, local1.jx, local1.jy + local1.py, local1.jz)
      local1.cnt = local1.cnt + 1
      WaitFrame(1)
    end
  end

  local1.camera = GetCameraDist()
  ChangeCameraDist(130, 1)
  WaitCameraDist()
  HideParty(1, true)
  HideParty(2, true)
  DispExtraCharacter(false)
  local1.HEROINE = LoadUnit(1, 19)
  local1.LICIRU = LoadUnit(4, 19)
  local1.BOX = LoadUnit(20, 58)
  local1.x, local1.y, local1.z = 0.2, 0.0078, 5.25
  SetUnitPos(0, local1.x + 0.6, local1.y, local1.z + 0)
  SetUnitPos(local1.HEROINE, local1.x + 0.2, local1.y, local1.z + 0.5)
  SetUnitPos(local1.LICIRU, local1.x + 0.4, local1.y, local1.z + 0.3)
  SetUnitPos(local1.BOX, local1.x, local1.y, local1.z)
  SetEventMoveSpeedRate(0, 0.8)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("リーシル ", "Lisir　", "Lisir　", local1.LICIRU)
  SetUnitDir(0, 6)
  SetUnitDir(local1.HEROINE, 1)
  SetUnitDir(local1.LICIRU, 1)
  SetUnitDir(local1.BOX, 1)
  EventCameraMode()
  LoadMesData("s0097h.msg")
  MoveCameraBetween(local1.LICIRU, local1.BOX, 1)
  SetBgmVolume(0, 100)
  SetUnitMotion(0, 2)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 2)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitMotion(local1.LICIRU, 2)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  Fadein(true, false, 60)
  WaitFade()
  WaitFrame(40)
  PlayBgm(8)
  SetFieldBgmNo(8)
  SetMes(0)
  WaitTime(0.5)
  SetUnitMotion(0, 1)
  SetUnitFixMotionFlag(0, false)
  SetUnitMotion(local1.HEROINE, 1)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  SetUnitMotion(local1.LICIRU, 1)
  SetUnitFixMotionFlag(local1.LICIRU, false)
  WaitTime(1)
  SetUnitDir(0, 7)
  SetUnitDir(local1.HEROINE, 3)
  SetUnitDir(local1.LICIRU, 3)
  x, y, z = GetUnitPos(local1.BOX)
  MoveUnit(0, x + 0.1, y, z)
  WaitMoveUnit(0)
  WaitTime(0.7)
  SetMes(1)
  WaitTime(0.5)
  PlaySe(44)
  SetUnitMotion(local1.BOX, 14)
  x, y, z = GetUnitPos(local1.BOX)
  CreateEffect(x, 0.15, z + 0.15, 2, 246)
  WaitTime(0.8)
  PlaySe(4, 127)
  SetMes(2)
  WaitTime(0.5)
  StartEmotion(local1.LICIRU, 22)
  JumpUnit(local1.LICIRU, 0.4)
  JumpUnit(local1.LICIRU, 0.4)
  SetMes(3)
  WaitTime(0.5)
  EndEmotion(local1.LICIRU)
  SetUnitDir(0, 1)
  SetMes(4)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  AddItem(22, 22, 1)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.LICIRU)
  UnloadUnit(local1.BOX)
  SetUnitPos(0, 0.948, 0.0078, 5.73)
  UnloadMesData()
  ClearTalkInfo()
  DispExtraCharacter(true)
  OnGameFlag(1654)
  ChangeCameraDist(local1.camera, 1)
  WaitCameraDist()
  CharCameraMode(0)
  HideParty(1, false)
  HideParty(2, false)
  PlacePartyNearHero()
  OffGameFlag(4004)
  OffGameFlag(4001)
  OffGameFlag(4000)
  OffGameFlag(4006)
  OffGameFlag(4007)
  Fadein(true, true, 60)
  WaitFade()
end
