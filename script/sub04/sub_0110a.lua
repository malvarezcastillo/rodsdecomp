if GetGameProgress() >= 500 then
  if CheckGameFlag(439) == true then
    ChangeScript("/script/sub04/sub_0110b.lbn")
    return
  elseif CheckGameFlag(438) == true then
    ChangeScript("/script/sub04/sub_0110c.lbn")
    return
  elseif CheckGameFlag(435) == true then
    ChangeScript("/script/sub04/sub_0110d.lbn")
    return
  elseif GetQuestID() ~= -1 and GetQuestID() ~= 110 then
    ChangeScript("/script/sub04/sub_0110d.lbn")
    return
  elseif CheckGameFlag(435) == false then
    ChangeScript("/script/sub04/sub_0110e.lbn")
    return
  end
else
  ChangeScript("/script/sub04/sub_0110f.lbn")
  return
end
