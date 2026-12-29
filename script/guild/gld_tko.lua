if GetJob(0) == 7 then
  ChangeScript("/script/guild/gld_jobchg_kwo.lbn")
  return
elseif GetJob(0) == 14 then
  ChangeScript("/script/guild/gld_limit_kwo.lbn")
  return
else
  ChangeScript("/script/guild/gld_jobchg_tko.lbn")
  return
end
