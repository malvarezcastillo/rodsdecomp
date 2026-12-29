Fadeout(true, true, 0, 60)
WaitFade()
do
  local local1 = {}
  local local2, local3, local4
  StopBgm(120)
  WaitFrame(60)
  PlayBgm(13)
  LoadMesData("s0020f.msg")

  local function GetMidpoint(unit1, unit2) -- lines 1019-1033
    local1.a, local1.b, local1.c = GetUnitPos(unit1)
    local1.aa, local1.bb, local1.cc = GetUnitPos(unit2)
    local1.ra = (local1.a + local1.aa) / 2
    local1.rb = (local1.b + local1.bb) / 2
    local1.rc = (local1.c + local1.cc) / 2
    return local1.ra, local1.rb, local1.rc
  end

  local function PlacePartyNearHero() -- lines 1039-1101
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

  local function SetCameraToUnit(unit) -- lines 1107-1115
    EventCameraMode()
    local1.a, local1.b, local1.c = GetUnitPos(unit)
    SetCameraPos(local1.a, local1.b, local1.c + -0.25)
  end

  local1.UNITID = 56
  local1.X, local1.Y, local1.Z = GetUnitPos(SearchUnitID(20, local1.UNITID))
  local1.Z = local1.Z + -0.25 + 0.25
  local1.X = local1.X - 0.2
  DispExtraCharacter(false)
  local1.OTTARU = LoadUnit(20, local1.UNITID)
  local1.RUCIFY = LoadUnit(2, 1)
  local1.HEROINE = LoadUnit(1, 32)
  SetUnitPos(local1.OTTARU, local1.X, local1.Y, local1.Z)
  local2, local3, local4 = GetUnitPos(local1.OTTARU)
  SetUnitPos(0, local2 + 0.6, local3, local4)
  SetUnitPos(local1.RUCIFY, local2 + 0.6, local3, local4 + 0.3)
  SetUnitPos(local1.HEROINE, local2 + 0.3, local3, local4 - 0.1)
  RegistTalkInfoL("<HERO>", "<HERO>", "<HERO>", 0)
  RegistTalkInfoL("ルシフィ ", "Lucifi　", "Lucifi　", local1.RUCIFY)
  RegistTalkInfoL("<HEROINE>", "<HEROINE>", "<HEROINE>", local1.HEROINE)
  RegistTalkInfoL("オッタル ", "Attar　", "Attar　", local1.OTTARU)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.OTTARU, 1)
  HideParty(1, true)
  HideParty(2, true)
  OnGameFlag(4001)
  OnGameFlag(4000)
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
  local1.EMOON_OTTARU = 90
  local1.camera = GetCameraDist()
  ChangeCameraDist(130)
  EventCameraMode()
  local2, local3, local4 = GetMidpoint(0, local1.OTTARU)
  SetCameraPos(local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitTime(0.5)
  Fadein(true, false, 60)
  WaitFade()
  local2, local3, local4 = GetMidpoint(0, local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  StartAutoEmotion(local1.OTTARU, 0, 1)
  SetMes(0)
  WaitTime(0.5)
  local1.VISERUK = LoadUnit(3, 5)
  local2, local3, local4 = GetUnitPos(local1.OTTARU)
  SetUnitPos(local1.VISERUK, local2 + 0.5, local3, local4 + 1.3)
  RegistTalkInfoL("ヴィセルク ", "Viselc　", "Viselc　", local1.VISERUK)
  SetUnitDir(local1.VISERUK, 3)
  SetMes(1)
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_FAST, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  CharCameraMode(local1.VISERUK)
  MoveUnit(local1.VISERUK, -0.3, 0, -1, true)
  WaitMoveUnit(local1.VISERUK)
  WaitTime(0.5)
  SetUnitDir(local1.VISERUK, 2)
  SetMes(2)
  WaitTime(0.5)
  SetCameraToUnit(local1.VISERUK)
  local2, local3, local4 = GetMidpoint(0, local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_NORMAL, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  SetMes(3)
  WaitTime(0.5)
  MoveUnit(0, -0.2, 0, 0.15, true)
  WaitMoveUnit(0)
  local2, local3, local4 = GetUnitPos(local1.VISERUK)
  MoveCamera(local1.FLAME_CAMERA_FAST, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.3)
  SetMes(4)
  WaitTime(0.5)
  SetMes(5)
  WaitTime(0.5)
  SetEventMoveSpeedRate(local1.OTTARU, 1)
  MoveUnit(0, 0.3, 0, -0.3, true)
  MoveUnit(local1.HEROINE, 0.2, 0, -0.2, true)
  MoveUnit(local1.RUCIFY, 0.2, 0, 0.2, true)
  MoveUnit(local1.OTTARU, 0.6, 0, 0.5, true)
  WaitMoveUnit(0)
  WaitMoveUnit(local1.HEROINE)
  WaitMoveUnit(local1.RUCIFY)
  WaitMoveUnit(local1.OTTARU)
  SetUnitDir(0, 0)
  SetUnitDir(local1.RUCIFY, 3)
  SetUnitDir(local1.HEROINE, 0)
  SetUnitDir(local1.OTTARU, 0)
  WaitTime(0.5)
  CharCameraMode(local1.VISERUK)
  MoveUnit(local1.VISERUK, -20.9, 0.5078, -9.5)
  WaitMoveUnit(local1.VISERUK)
  WaitTime(2)
  ShakeCamera(5, 0.5)
  CreateEffect(-21.5, 0.5078, -9.791, 2, 234)
  PlaySe(131, 90)
  WaitTime(0.8)
  PlaySe(131, 30)
  ShakeCamera(-1, 0.2)
  WaitTime(0.3)
  PlaySe(131, 60)
  WaitTime(0.5)
  PlaySe(131)
  ShakeCamera(5, 0.5)
  WaitShakeCamera()
  WaitTime(1.5)
  Fadeout(true, false, 1, 20)
  WaitFade()
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(local1.VISERUK)
  local1.efe = CreateEffect(local2 - 0.35, local3 + 0.03, local4, 2, 147)
  DispMapModel(1, false)
  Fadein(true, false, 20)
  WaitFade()
  WaitTime(1)
  SetMes(6)
  WaitTime(0.5)
  SetUnitDir(local1.VISERUK, 1)
  SetMes(7)
  WaitTime(0.5)
  local1.frm = 120
  SetUnitAlpha(local1.VISERUK, 0, 0.5)
  local1.x, local1.y, local1.z = GetUnitPos(local1.VISERUK)
  local1.x01, local1.y, local1.z01 = GetUnitPos(local1.VISERUK)
  local1.x01 = local1.x01 - 0.3
  SetUnitMotion(local1.VISERUK, 0)
  SetUnitDir(local1.VISERUK, 0)
  while local1.frm > 0 do
    local1.r = (120 - local1.frm) / 120
    local1.x = local1.x + (local1.x01 - local1.x) * local1.r
    SetUnitPos(local1.VISERUK, local1.x, local1.y, local1.z)
    local1.frm = local1.frm - VPF()
    Pass()
  end
  WaitTime(0.5)
  SetCameraToUnit(local1.VISERUK)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(local1.FLAME_CAMERA_FAST, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(8)
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(local1.OTTARU)
  MoveCamera(local1.FLAME_CAMERA_FAST, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetUnitDir(local1.OTTARU, 2)
  SetMes(9)
  WaitTime(0.5)
  MoveUnit(local1.OTTARU, -23, 0.5078, -9.791)
  WaitMoveUnit(local1.OTTARU)
  local2, local3, local4 = GetUnitPos(local1.RUCIFY)
  MoveCamera(local1.FLAME_CAMERA_FAST, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.5)
  SetMes(10)
  WaitTime(0.5)
  local2, local3, local4 = GetUnitPos(0)
  MoveCamera(local1.FLAME_CAMERA_FAST, local2, local3, local4 - local1.DEMOCAMERA_Z)
  WaitMoveCamera()
  WaitTime(0.3)
  SetMes(11)
  SetBgmVolume(0, 120)
  WaitTime(0.5)
  AddGuildFame(50)
  Fadeout(true, false, 0, 60)
  WaitFade()
  OnGameFlag(1914)
  SetMainQuestID(16)
  UnloadUnit(local1.RUCIFY)
  UnloadUnit(local1.HEROINE)
  UnloadUnit(local1.VISERUK)
  UnloadUnit(local1.OTTARU)
  UnloadUnit(SearchUnitID(20, local1.UNITID))
  DispExtraCharacter(true)
  ClearTalkInfo()
  UnloadMesData()
  HideParty(1, false)
  HideParty(2, false)
  DeleteEffect(local1.efe)
  OffGameFlag(4000)
  ChangeCameraDist(local1.camera)
  WaitCameraDist()
  CharCameraMode(0)
  ChangeMap(14, 5, 0)
  SetUnitPos(0, 8.993408, 0.0078, -0.108936)
  PlacePartyNearHero()
  Fadein(true, true, 60)
  WaitFade()
  ChangeScript("/script/event/fieldmap_in.lbn")
end
