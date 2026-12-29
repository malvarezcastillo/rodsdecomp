Fadeout(true, true, 0, 60)
WaitTime(0.5)
DeleteAllEnemy()
WaitFade()
do
  local local1 = {}

  local function PlacePartyNearHero() -- lines 1007-1063
    Pass()
    local1.PT1 = GetChrType(1)
    local1.PT2 = GetChrType(2)
    local1.x, local1.y, local1.z = GetUnitPos(0)
    local1.dir = GetUnitDir(0)
    if local1.dir == 6 then
      local1.dir = 1
    elseif local1.dir == 4 then
      local1.dir = 2
    elseif local1.dir == 7 then
      local1.dir = 0
    elseif local1.dir == 5 then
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

  local local3, local4, local5
  LoadMesData("s0044i.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1075-1089
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PushBackUnit(unit, stepX, stepZ) -- lines 1093-1131
    local1.BACK_X = stepX
    local1.BACK_Z = stepZ
    local1.UNIT = unit
    local1.COUNT = 0
    local1.ax, local1.ay, local1.az = GetUnitPos(local1.UNIT)
    local1.cnt = 10
    while local1.cnt > 0 do
      local1.ax = local1.ax + local1.BACK_X
      local1.az = local1.az + local1.BACK_Z
      SetUnitPos(local1.UNIT, local1.ax, local1.ay, local1.az)
      WaitFrame(1)
      local1.cnt = local1.cnt - 1
    end
  end

  HideParty(1, true)
  HideParty(2, true)
  local1.HEROINE = LoadUnit(20, 66)
  local1.LICIRU = LoadUnit(4, 1)
  local1.x, local1.y, local1.z = -6.88, 0.0078, -17
  SetUnitPos(local1.HEROINE, local1.x + 0.25, local1.y, local1.z + 0.2)
  SetUnitPos(0, local1.x, local1.y, local1.z)
  SetUnitPos(local1.LICIRU, local1.x - 1.5, local1.y, local1.z + 0.5)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(0, 0)
  local1.WAIT_TENGO = 0.4
  local1.WAIT_LONG = 1.5
  local1.WAIT_NORMAL = 1
  local1.WAIT_SHORT = 0.7
  local1.DEMOCAMERA_Z = 0.3
  local1.FLAME_CAMERA_TOPFAST = 20
  local1.FLAME_CAMERA_FAST = 30
  local1.FLAME_CAMERA_NORMAL = 45
  local1.FLAME_CAMERA_LATE = 60
  local1.EMOON_NORMAL = 96
  local1.EMOON_NIGHTINFO = local1.EMOON_NORMAL
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  SetCameraPos(local1.x - 1.5, local1.y, local1.z + 0.5 + -0.25)
  WaitTime(0.5)
  OnGameFlag(4001)
  OnGameFlag(4000)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  Fadein(true, false, 60)
  WaitFade()
  WaitTime(0.5)
  MoveUnit(local1.LICIRU, -1, 0, 0.3, true)
  WaitTime(0.5)
  WaitTime(0.5)
  StartAutoEmotion(0, 0, 1)
  local3, local4, local5 = GetMidpoint(0, local1.HEROINE)
  MoveCamera(40, local3, local4, local5 + -0.25)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(0)
  WaitTime(0.5)
  SetUnitMotion(local1.HEROINE, 6)
  SetUnitFixMotionFlag(local1.HEROINE, false)
  WaitTime(1)
  SetMes(1)
  WaitTime(0.5)
  Fadeout(true, false, 0, 60)
  WaitFade()
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.LICIRU)
  OnGameFlag(830)
  SetMainQuestID(40)
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  HideParty(1, false)
  HideParty(2, false)
  OffGameFlag(4001)
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
end
