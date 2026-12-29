local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -0.05
MapInfo.Camera.Z0 = 13.3
MapInfo.Camera.X1 = 18
MapInfo.Camera.Z1 = 18
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0,
  Y0 = -2,
  Z0 = 13.4,
  X1 = 7.5,
  Y1 = 2,
  Z1 = 13.200000000000001,
  Action = 0,
  MapType = 18,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.1,
  Y0 = -2,
  Z0 = 13.5,
  X1 = -0.30000000000000004,
  Y1 = 2,
  Z1 = 18,
  Action = 0,
  MapType = 18,
  MapNo = 8,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -8.02,
  Y = 0.028,
  Z = 6.7
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -8.05,
  Y = 0,
  Z = 6.9697
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(192) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1809.lbn",
    X = 15.9871,
    Y = 0.0078,
    Z = 15.0618
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 15.6331,
  Y = 0.0078,
  Z = 14.9912
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 11,
  Y = 0.0078,
  Z = 14.9912
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8,
  Y = 0.0078,
  Z = 14.9912
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5,
  Y = 0.0078,
  Z = 14.9912
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2,
  Y = 0.0078,
  Z = 14.9912
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 4
MapInfo.PopTime = 4
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = 4.32,
    EfcPosY = 0.38,
    EfcPosZ = 14.2,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = 5.32,
    EfcPosY = 0.38,
    EfcPosZ = 14.2,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 2
SetFieldBgmNo(4)
